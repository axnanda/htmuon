#!/usr/bin/env python3
"""minify.py -- token-level minifier for a single-file C++ contest solver (GCC / MinGW).

    python3 minify.py READABLE.cpp MINIFIED.cpp [--map FILE] [--keep NAME]... [--cc COMPILER]... [--no-macros]

The readable file stays the source of truth: patch the readable file, then re-run this script.  MINIFIED.cpp is
only written when the built-in verification passes (exit status 0); otherwise the candidate is left in
MINIFIED.cpp.rejected and the exit status is 1.  Scratch files go to MINIFIED.cpp.tmp/ (or --tmp DIR).
Needs python3, the compilers (default: g++ and x86_64-w64-mingw32-g++ when installed) and, optionally, c++filt.
Runs single-threaded, about 2 minutes for a 60 kB solver.

Everything happens on the preprocessing-token level; nothing is re-parsed or re-ordered, so evaluation order,
types, constants and control flow cannot change:

  1. comments and white space are stripped, lines are joined (directives keep their own line, lines stay
     shorter than --max-line, default 3000);
  2. user-declared identifiers (locals, parameters, lambdas, struct members, labels, typedefs, macros, macro
     parameters) are renamed through ONE global bijection old spelling -> new spelling, so scoping and shadowing
     are preserved by construction.  The compilers decide what is user-declared: an identifier is renamed to a
     long unique name and the file must still compile with every --cc.  Kept verbatim: keywords, library names,
     intrinsics, everything starting with '_', main, attribute arguments, extern "C" names, identifiers tested
     by #if/#ifdef that the file does not #define, macros #defined before a later #include, string and
     character literals (so the env names "SEED" / "TL" / "MAXIT" are untouched), and
     ** every identifier that is part of an assembler symbol name ** (static/global variables and functions,
     static locals, functions containing lambdas or local statics, classes used in signatures/templates; taken
     from the -O0 and -O2 assembly of the readable file).  The last rule is needed because GCC's code generation
     depends on symbol names (cse.cc hashes a SYMBOL_REF by its characters): renaming a global changes register
     allocation here and there.  Such names are shortened through macro aliases instead (#define x Qsum), which
     leaves the compiler's view unchanged.
     New names come from a pool that is checked with the compilers to be free at global scope (not a library
     name visible through `using namespace std`, not a macro);
  3. numeric literals get the shortest spelling of the identical value and type
     (0.002 -> 2e-3, 8000.0 -> 8e3, 1.0f -> 1.f, 0xffff -> 65535; suffixed/hex-float literals are not touched);
  4. repeated token sequences become object-like macros (greedy, largest saving first, then macros that do not
     pay with the final names are inlined again).  A sequence that is bracket-balanced and has no top-level comma
     may be replaced anywhere; any other sequence (e.g. `for(int`, `+1]`) only where it does not start inside the
     argument list of a call of a non-user identifier, because a library function may be a function-like macro
     (the AVX intrinsics are macros at -O0).  The block of generated #defines is placed before the first code
     token, i.e. after the leading #include lines;
  5. verification (skipped with --no-verify), for every compiler:
       a. -E at -O2 and at -O0: the tokens of the main file are identical after applying the rename map to the
          readable side (and the literal shortening to both sides); everything coming from headers is identical
          verbatim (so no generated macro leaked into a header included later);
       b. -O2 -S: the assembly is byte-identical after dropping the .file / .ident lines (no symbol
          normalisation is needed because symbol-name identifiers are kept);
       c. the executables linked from that assembly with -s are byte-identical.
     (-O0 assembly is not compared: at -O0 GCC keeps jumps per source line, joining lines alone changes it.)

Not supported / will make the verification fail instead of producing a wrong file: raw string literals,
identifiers that are stringified or pasted by the file's own macros (#x, a##b), assert()/__LINE__/__FILE__
(line numbers and expression text change), #include of a not-yet-included header after the first code line.
"""
import sys, re, os, subprocess, argparse, hashlib, shutil, time

# ----------------------------------------------------------------------------
# tokenizer
# ----------------------------------------------------------------------------
PUNCT = ['<<=', '>>=', '<=>', '...', '->*', '::', '->', '.*', '++', '--', '<<', '>>', '<=', '>=', '==', '!=',
         '&&', '||', '+=', '-=', '*=', '/=', '%=', '&=', '|=', '^=', '##', '<:', ':>', '<%', '%>', '%:',
         '{', '}', '[', ']', '(', ')', '#', ';', ':', '?', '.', '~', '!', '+', '-', '*', '/', '%', '^', '&', '|',
         '=', '<', '>', ',', '\\', '@', '$', '`']
TOK_RE = re.compile(r'''
 (?P<nl>\n)
|(?P<ws>[ \t\r\f\v]+)
|(?P<lc>//[^\n]*)
|(?P<bc>/\*.*?\*/)
|(?P<raw>(?:u8|u|U|L)?R")
|(?P<str>(?:u8|u|U|L)?"(?:[^"\\\n]|\\.)*")
|(?P<chr>(?:u8|u|U|L)?'(?:[^'\\\n]|\\.)+')
|(?P<num>\.?[0-9](?:[eEpP][+-]|[0-9A-Za-z_.]|'[0-9A-Za-z_](?!'))*)
|(?P<id>[A-Za-z_][A-Za-z0-9_]*)
|(?P<punct>''' + '|'.join(re.escape(p) for p in PUNCT) + r''')
''', re.X | re.S)

KEYWORDS = set('''alignas alignof and and_eq asm auto bitand bitor bool break case catch char char8_t char16_t
char32_t class compl concept const consteval constexpr constinit const_cast continue co_await co_return co_yield
decltype default delete do double dynamic_cast else enum explicit export extern false float for friend goto if
inline int long mutable namespace new noexcept not not_eq nullptr operator or or_eq private protected public
register reinterpret_cast requires return short signed sizeof static static_assert static_cast struct switch
template this thread_local throw true try typedef typeid typename union unsigned using virtual void volatile
wchar_t while xor xor_eq final override import module defined restrict'''.split())
# names never handed out even if the local headers do not declare them (other libc / other compiler versions)
STATIC_BLACKLIST = set('y0 y1 yn j0 j1 jn tm ws I NULL EOF NAN PI M_E BC UP PC'.split())
ALWAYS_KEEP = {'main'}


class LexError(Exception):
    pass


def lex(text):
    """-> list of (kind, text, had_ws_before); kinds: nl id num str chr punct. Comments/whitespace dropped."""
    out = []
    pos, n, ws = 0, len(text), False
    while pos < n:
        m = TOK_RE.match(text, pos)
        if not m:
            raise LexError('cannot tokenize at offset %d: %r' % (pos, text[pos:pos + 30]))
        k = m.lastgroup
        pos = m.end()
        if k in ('ws', 'lc'):
            ws = True
            continue
        if k == 'bc':
            ws = True
            continue
        if k == 'raw':
            raise LexError('raw string literals are not supported')
        out.append((k, m.group(), ws))
        ws = False
    return out


_ns_cache = {}


def needs_space(a, b):
    """True if the texts of two adjacent tokens must be separated by white space."""
    key = (a, b)
    r = _ns_cache.get(key)
    if r is None:
        if a[-1] in '"\'' and (b[0].isalnum() or b[0] == '_'):
            r = True  # user-defined-literal suffix
        else:
            try:
                r = [t[1] for t in lex(a + b)] != [a, b]
            except LexError:
                r = True
        _ns_cache[key] = r
    return r


# ----------------------------------------------------------------------------
# numeric literals
# ----------------------------------------------------------------------------
_FLT = re.compile(r'^(?:(\d*)\.(\d*)|(\d+))(?:[eE]([+-]?\d+))?([fFlL]?)$')


def shorten_num(t):
    """Shortest spelling of the identical value with the identical type."""
    if re.match(r'^0[xX][0-9a-fA-F]+$', t):  # unsuffixed hex integer
        v = int(t, 16)
        if v <= 0x7fffffff and len(str(v)) < len(t):  # int in both spellings
            return str(v)
        return t
    m = _FLT.match(t)
    if not m or (m.group(3) is not None and m.group(4) is None):
        return t  # integer or something we do not touch (hex floats, suffixed ints, ...)
    ip, fp, ip2, ex, suf = m.groups()
    if ip2 is not None:
        ip, fp = ip2, ''
    if ip == '' and fp == '':
        return t
    e = int(ex) if ex else 0
    digits = (ip + fp).lstrip('0')
    e -= len(fp)
    if digits == '':
        cands = ['0.', '.0', '0e0']
    else:
        z = len(digits) - len(digits.rstrip('0'))
        digits = digits[:len(digits) - z]
        e += z  # value = digits * 10**e, digits has no leading/trailing zeros
        cands = [digits + 'e' + str(e)]
        if e >= 0:
            cands.append(digits + '0' * e + '.')
        elif -e < len(digits):
            cands.append(digits[:e] + '.' + digits[e:])
        else:
            cands.append('.' + '0' * (-e - len(digits)) + digits)
    best = min(cands, key=len) + suf
    return best if len(best) < len(t) else t


# ----------------------------------------------------------------------------
# source model
# ----------------------------------------------------------------------------
class T:
    __slots__ = ('k', 't', 'q', 'par')

    def __init__(self, k, t):
        self.k, self.t, self.q, self.par = k, t, False, False


class Item:
    """kind: code | include | pragma | define | cond"""

    def __init__(self, kind):
        self.kind = kind
        self.toks = []  # code: tokens; define: body tokens; cond: tokens after '#'
        self.raw = ''
        self.name = None
        self.params = None


def parse(text):
    text = text.replace('\r\n', '\n').replace('\\\n', '')
    toks = lex(text)
    lines, cur = [], []
    for k, t, ws in toks:
        if k == 'nl':
            lines.append(cur)
            cur = []
        else:
            cur.append((k, t, ws))
    lines.append(cur)
    items = []
    for ln in lines:
        if not ln:
            continue
        if ln[0][1] in ('#', '%:'):
            if len(ln) == 1:
                continue
            d = ln[1][1]
            if d == 'include':
                it = Item('include')
                it.raw = ''.join(t for _, t, _ in ln[2:])
            elif d == 'pragma':
                it = Item('pragma')
                s = ''
                for i, (k, t, ws) in enumerate(ln[2:]):
                    s += (' ' if i == 0 or ws else '') + t
                it.raw = '#pragma' + s
            elif d == 'define':
                it = Item('define')
                it.name = T('id', ln[2][1])
                rest = ln[3:]
                if rest and rest[0][1] == '(' and not rest[0][2]:
                    it.params = []
                    i = 1
                    while rest[i][1] != ')':
                        if rest[i][1] != ',':
                            it.params.append(T(rest[i][0], rest[i][1]))
                        i += 1
                    rest = rest[i + 1:]
                it.toks = [T(k, t) for k, t, _ in rest]
                if it.params is not None:
                    pn = {p.t for p in it.params}
                    for x in it.toks:
                        if (x.k == 'id' and x.t in pn) or x.t in ('#', '##') or x.t == '__VA_ARGS__':
                            x.par = True
            else:
                it = Item('cond')
                it.name = d
                it.toks = [T(k, t) for k, t, _ in ln[2:]]
            items.append(it)
        else:
            if items and items[-1].kind == 'code':
                it = items[-1]
            else:
                it = Item('code')
                items.append(it)
            it.toks += [T(k, t) for k, t, _ in ln]
    for it in items:
        prev = None
        for x in it.toks:
            x.q = prev in ('.', '->', '::')
            prev = x.t
    return items


def all_token_lists(items):
    for it in items:
        if it.kind in ('code', 'define', 'cond'):
            yield it, it.toks


def match_close(toks, i):
    """index of the bracket matching toks[i] (an opening bracket), or len(toks)."""
    op = toks[i].t
    cl = {'(': ')', '[': ']', '{': '}'}[op]
    d = 0
    for j in range(i, len(toks)):
        if toks[j].t == op:
            d += 1
        elif toks[j].t == cl:
            d -= 1
            if d == 0:
                return j
    return len(toks)


def forced_keep(items, extra):
    keep = set(ALWAYS_KEEP) | set(extra)
    defined = {it.name.t for it in items if it.kind == 'define'}
    last_inc = max([i for i, it in enumerate(items) if it.kind == 'include'] or [-1])
    for i, it in enumerate(items[:last_inc + 1]):
        if it.kind == 'define':  # a short new name could change the meaning of the headers included later
            keep.add(it.name.t)
    for it, toks in all_token_lists(items):
        if it.kind == 'cond':
            for x in toks:
                if x.k == 'id' and x.t not in defined:
                    keep.add(x.t)
            continue
        n = len(toks)
        for i, x in enumerate(toks):
            if x.k != 'id':
                continue
            if x.t.startswith('_'):
                keep.add(x.t)
            if x.t in ('__attribute__', '__attribute', '__declspec', '__asm__', '__asm', 'asm') and i + 1 < n \
                    and toks[i + 1].t == '(':
                for y in toks[i + 1:match_close(toks, i + 1) + 1]:
                    if y.k == 'id':
                        keep.add(y.t)
            if x.t == 'extern' and i + 1 < n and toks[i + 1].k == 'str':
                j = i + 2
                if j < n and toks[j].t == '{':
                    e = match_close(toks, j)
                else:
                    e = j
                    while e < n and toks[e].t not in (';', '{'):
                        e += 1
                    if e < n and toks[e].t == '{':
                        e = match_close(toks, e)
                for y in toks[i:e + 1]:
                    if y.k == 'id':
                        keep.add(y.t)
        for i in range(n - 1):  # [[attribute]]
            if toks[i].t == '[' and toks[i + 1].t == '[':
                for y in toks[i + 1:match_close(toks, i + 1) + 1]:
                    if y.k == 'id':
                        keep.add(y.t)
    return keep


# ----------------------------------------------------------------------------
# plain emitter (used for the oracle sources; one logical line per item)
# ----------------------------------------------------------------------------
def join_tokens(texts):
    out = []
    prev = None
    for t in texts:
        if prev is not None and needs_space(prev, t):
            out.append(' ')
        out.append(t)
        prev = t
    return ''.join(out)


def emit_plain(items, tf):
    """tf(tok) -> text"""
    lines = []
    for it in items:
        if it.kind == 'include':
            lines.append('#include ' + it.raw)
        elif it.kind == 'pragma':
            lines.append(it.raw)
        elif it.kind == 'cond':
            lines.append('#' + it.name + ' ' + join_tokens([tf(x) for x in it.toks]))
        elif it.kind == 'define':
            s = '#define ' + tf(it.name)
            if it.params is not None:
                s += '(' + ','.join(tf(p) for p in it.params) + ')'
            lines.append(s + ' ' + join_tokens([tf(x) for x in it.toks]))
        else:
            lines.append(join_tokens([tf(x) for x in it.toks]))
    return '\n'.join(lines) + '\n'


# ----------------------------------------------------------------------------
# compiler helpers
# ----------------------------------------------------------------------------
class Ctx:
    def __init__(self, ccs, std, tmp, verbose):
        self.ccs, self.std, self.tmp, self.verbose = ccs, std, tmp, verbose
        self.n = 0
        self.asm_cache = set()
        self.t0 = time.time()

    def log(self, *a):
        if self.verbose:
            print('[%4.0fs]' % (time.time() - self.t0), *a, file=sys.stderr, flush=True)

    def path(self, name):
        return os.path.join(self.tmp, name)

    def write(self, name, text):
        p = self.path(name)
        with open(p, 'w', newline='\n') as f:
            f.write(text)
        return p

    def run(self, cmd):
        self.n += 1
        r = subprocess.run(cmd, stdout=subprocess.PIPE, stderr=subprocess.PIPE, cwd=self.tmp)
        return r.returncode, r.stdout.decode('utf-8', 'replace'), r.stderr.decode('utf-8', 'replace')

    def syntax(self, cc, path):
        return self.run([cc, '-std=' + self.std, '-O2', '-fsyntax-only', '-Werror=attributes',
                         '-fno-diagnostics-show-caret', '-x', 'c++', path])


def prefix_source(items):
    """the #include lines (+ using-directives) of the source, for header queries"""
    s = ''
    for it in items:
        if it.kind == 'include':
            s += '#include ' + it.raw + '\n'
    for it in items:
        if it.kind == 'code':
            tk = it.toks
            for i in range(len(tk) - 3):
                if tk[i].t == 'using' and tk[i + 1].t == 'namespace' and tk[i + 3].t == ';':
                    s += 'using namespace ' + tk[i + 2].t + ';\n'
    return s


def header_info(ctx, items):
    """identifiers occurring in the preprocessed headers and all macro names (any compiler, -O0/-O2)"""
    idents, macros = set(), set()
    p = ctx.write('hdr.cpp', prefix_source(items))
    for cc in ctx.ccs:
        for opt in ('-O0', '-O2'):
            rc, out, err = ctx.run([cc, '-std=' + ctx.std, opt, '-E', '-dD', '-x', 'c++', p])
            if rc:
                raise SystemExit('header preprocessing failed with %s:\n%s' % (cc, err[:2000]))
            for line in out.split('\n'):
                if line.startswith('#define '):
                    m = re.match(r'#define\s+([A-Za-z_]\w*)', line)
                    macros.add(m.group(1))
            idents.update(re.findall(r'[A-Za-z_]\w*', out))
    return idents, macros


def asm_of(ctx, cc, opt, path, tag):
    """compile to assembly (cached per call site tag) -> text or raises"""
    out = ctx.path('%s_%s_%s.s' % (tag, re.sub(r'\W', '', os.path.basename(cc)), opt.strip('-')))
    if (out, path) in ctx.asm_cache:
        return open(out).read()
    ctx.asm_cache.add((out, path))
    rc, o, err = ctx.run([cc, opt, '-std=' + ctx.std, '-S', '-x', 'c++', path, '-o', out])
    if rc:
        raise SystemExit('%s %s -S failed for %s:\n%s' % (cc, opt, path, err[:3000]))
    return open(out).read()


def symbol_contributors(ctx, p_orig):
    """identifiers that are part of an assembler symbol name (-O0 or -O2, any compiler).

    GCC's code generation is not independent of the names of the symbols it emits (e.g. cse.cc hashes a
    SYMBOL_REF by the characters of its name), so these identifiers keep their spelling: static/global variables
    and functions, static locals, functions containing lambdas or local statics, classes appearing in
    signatures or template arguments.  In the Itanium mangling every source name appears as <length><name>."""
    syms, plain = set(), set()
    for cc in ctx.ccs:
        for opt in ('-O0', '-O2'):
            text = asm_of(ctx, cc, opt, p_orig, 'orig')
            syms.update(re.findall(r'[A-Za-z_.$][\w.$]*', text))
            plain.update(re.findall(r'^([A-Za-z_.$][\w.$]*):', text, re.M))
            plain.update(re.findall(r'^\s*\.(?:comm|lcomm|local|globl|global|weak|set|def|type|size)\s+([A-Za-z_.$][\w.$]*)',
                                    text, re.M))
    names = set()
    mangled = sorted(x for x in syms if '_Z' in x)
    plain -= set(mangled)
    for x in plain:
        names.add(x)
        names.update(p_ for p_ in re.split(r'[.$]', x) if p_)
    dem = None
    if shutil.which('c++filt') and mangled:
        # c++filt does not know the .text$ / .rdata$ section prefixes of COFF: feed it the _Z... part
        cores = sorted({x[x.index('_Z'):] for x in mangled})
        r = subprocess.run(['c++filt'], input='\n'.join(cores).encode(), stdout=subprocess.PIPE)
        lines = r.stdout.decode().split('\n')
        if r.returncode == 0 and len(lines) >= len(cores):
            dem = dict(zip(cores, lines))
    for x in mangled:
        core = x[x.index('_Z'):]
        d = dem.get(core) if dem else None
        if d is not None and d != core:
            names.update(re.findall(r'(?<![\w])[A-Za-z_]\w*', d))
            continue
        # not demangled: every <length><name> candidate counts (superset)
        for m in re.finditer(r'(?<!\d)(\d+)', x):
            for k in range(len(m.group(1))):
                L2 = int(m.group(1)[k:])
                nm = x[m.end():m.end() + L2]
                if len(nm) == L2 and re.match(r'^[A-Za-z_]\w*$', nm):
                    names.add(nm)
    return names


def dead_items(ctx, items):
    """indices of code/define items that no compiler configuration compiles (inactive #if branches).
    Identifiers used there cannot be classified by the compilers."""
    lines = []
    for i, it in enumerate(items):
        if it.kind in ('code', 'define'):
            lines.append('zQzLIVE_%d_' % i)
        elif it.kind == 'cond':
            lines.append('#' + it.name + ' ' + join_tokens([x.t for x in it.toks]))
        elif it.kind == 'include':
            lines.append('#include ' + it.raw)
    # user macros may steer later conditionals: keep the #define lines themselves as well
    src = []
    k = 0
    for i, it in enumerate(items):
        if it.kind == 'pragma':
            continue
        if it.kind == 'define':
            src.append(emit_plain([it], lambda x: x.t).rstrip('\n'))
        src.append(lines[k])
        k += 1
    p = ctx.write('live.cpp', '\n'.join(src) + '\n')
    live = set()
    for cc in ctx.ccs:
        rc, out, err = ctx.run([cc, '-std=' + ctx.std, '-O2', '-E', '-x', 'c++', p])
        if rc:
            return set()  # cannot tell (e.g. #error): treat everything as live
        live.update(int(x) for x in re.findall(r'zQzLIVE_(\d+)_', out))
    return {i for i, it in enumerate(items) if it.kind in ('code', 'define') and i not in live}


MANG = 'zQz_%s_zQz'
MANG_RE = re.compile(r'zQz_(\w+?)_zQz')


def oracle_user_declared(ctx, items, cands, hdr_idents):
    """-> (full, unq): spellings that may be renamed everywhere / only where not preceded by . -> ::"""
    occ_q, occ_u, typepos = set(), set(), set()
    for it, toks in all_token_lists(items):
        n = len(toks)
        for i, x in enumerate(toks):
            if x.k != 'id' or x.t not in cands:
                continue
            (occ_q if x.q else occ_u).add(x.t)
            if i > 0 and toks[i - 1].t in ('namespace', 'using', 'typename', 'struct', 'class', 'enum', 'union'):
                typepos.add(x.t)
            if i + 1 < n:
                y = toks[i + 1]
                if (y.k == 'id' and y.t not in KEYWORDS) or y.t == '::':
                    typepos.add(x.t)
                elif y.t == '<':
                    for j in range(i + 2, min(n, i + 40)):
                        z = toks[j].t
                        if z in (';', '{', '}', ')', '&&', '||', '?'):
                            break
                        if z in ('>', '>>'):
                            if j + 1 < n and (toks[j + 1].k == 'id' or toks[j + 1].t in ('(', '{', '::', '*', '&')):
                                typepos.add(x.t)
                            break
        if it.kind == 'define':
            occ_u.add(it.name.t)
            for p_ in it.params or []:
                occ_u.add(p_.t)

    def compiles(full, unq):
        def tf(x):
            if x.k == 'id' and (x.t in full or (x.t in unq and not x.q)):
                return MANG % x.t
            return x.t
        bad = {}
        for cc in ctx.ccs:
            p = ctx.write('oracleA.cpp', emit_plain(items, tf))
            rc, out, err = ctx.syntax(cc, p)
            if rc:
                bad[cc] = [l for l in err.split('\n') if 'error' in l]
                if not bad[cc]:
                    bad[cc] = err.split('\n')
        return bad

    def admit(full, unq, batch, is_unq):
        batch = set(batch)
        rej = set()
        while batch:
            bad = compiles(full | (set() if is_unq else batch), unq | (batch if is_unq else set()))
            if not bad:
                break
            first, anyb = set(), set()
            for cc, lines in bad.items():
                for l in lines:
                    names = MANG_RE.findall(l)
                    inb = [x for x in names if x in batch]
                    anyb.update(inb)
                    if names and names[0] in batch:
                        first.add(names[0])
            fl = first or anyb or set(batch)
            ctx.log('  oracle A: rejected', len(fl), ' '.join(sorted(fl))[:300])
            batch -= fl
            rej |= fl
        return batch, rej

    full, unq = set(), set()
    sure = {c for c in cands if c not in hdr_idents}
    amb = cands - sure
    rej_all = set()
    for name, batch in (('not in headers', sure), ('ambiguous, value position', amb - typepos),
                        ('ambiguous, type position', amb & typepos)):
        ok, rej = admit(full, unq, batch, False)
        ctx.log('oracle A [%s]: %d admitted, %d rejected' % (name, len(ok), len(rej)))
        full |= ok
        rej_all |= rej
    while rej_all:  # victims of cascading errors get a second chance once the real culprits are known
        ok, rej = admit(full, unq, rej_all, False)
        ctx.log('oracle A [retry of rejected]: %d admitted (%s), %d rejected' % (len(ok), ' '.join(sorted(ok)), len(rej)))
        full |= ok
        rej_all = rej
        if not ok:
            break
    retry = {x for x in rej_all if x in occ_q and x in occ_u}
    if retry:
        ok, rej = admit(full, unq, retry, True)
        ctx.log('oracle A [unqualified only]: %d admitted (%s), %d rejected' % (len(ok), ' '.join(sorted(ok)), len(rej)))
        unq |= ok
    if compiles(full, unq):
        raise SystemExit('oracle A: internal error, final rename set does not compile')
    return full, unq


def name_stream():
    a = 'abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ'
    b = a + '0123456789_'
    for c in a:
        yield c
    for c in a:
        for d in b:
            yield c + d
    for c in a:
        for d in b:
            for e in b:
                yield c + d + e


def oracle_pool(ctx, items, forbidden, need):
    """-> list of >= need names that are free at global scope with every compiler"""
    pool = []
    gen = name_stream()
    pre = prefix_source(items)
    npre = pre.count('\n')
    while len(pool) < need:
        batch = []
        while len(batch) < max(64, need - len(pool) + 16):
            nm = next(gen)
            if nm not in forbidden and nm not in KEYWORDS and nm not in STATIC_BLACKLIST:
                batch.append(nm)
        bad = set()
        while True:
            live = [b for b in batch if b not in bad]
            src = pre + ''.join('static int %s;int zQzu%d(){return %s;}\n' % (b, i, b) for i, b in enumerate(live))
            p = ctx.write('oracleB.cpp', src)
            newbad = set()
            for cc in ctx.ccs:
                rc, out, err = ctx.syntax(cc, p)
                if rc:
                    found = False
                    for l in err.split('\n'):
                        m = re.match(r'.*oracleB\.cpp:(\d+):', l)
                        if m and 'error' in l:
                            k = int(m.group(1)) - npre - 1
                            if 0 <= k < len(live):
                                newbad.add(live[k])
                                found = True
                    if not found:
                        raise SystemExit('oracle B: cannot interpret diagnostics of %s:\n%s' % (cc, err[:2000]))
            if not newbad:
                break
            ctx.log('oracle B: not free:', ' '.join(sorted(newbad)))
            bad |= newbad
        pool += live
    return pool


# ----------------------------------------------------------------------------
# symbol stream + macro compression
# ----------------------------------------------------------------------------
class Sym:
    __slots__ = ('kind', 'text', 'body', 'ref', 'isid', 'user_fn_macro')

    def __init__(self, kind, text=None):
        self.kind, self.text, self.body, self.ref = kind, text, None, None
        self.isid = False
        self.user_fn_macro = False


class Seg:
    __slots__ = ('toks', 'prot', 'origin')

    def __init__(self, toks, origin):
        self.toks, self.origin = toks, origin
        self.prot = [False] * len(toks)


class Model:
    def __init__(self, items, full, unq):
        self.items = items
        self.syms = []
        self.intern = {}
        self.macros = []  # sym ids of generated macros, creation order
        self.full, self.unq = full, unq
        fn_macros = {it.name.t for it in items if it.kind == 'define' and it.params is not None}
        self.fn_macros = fn_macros
        self.segs = []
        self.item_seg = {}
        # user macros that a conditional directive evaluates (directly or through other user macros) must not
        # depend on generated macros, which are defined only before the first code token
        defs = {}
        for it in items:
            if it.kind == 'define':
                defs.setdefault(it.name.t, []).append(it)
        frozen, todo = set(), [x.t for it in items if it.kind == 'cond' for x in it.toks if x.k == 'id']
        while todo:
            nm = todo.pop()
            if nm in defs and nm not in frozen:
                frozen.add(nm)
                todo += [x.t for d in defs[nm] for x in d.toks if x.k == 'id']
        for it in items:
            if it.kind in ('code', 'define'):
                fz = it.kind == 'define' and it.name.t in frozen
                ids = [self.sym_of(x, unique=x.par or fz) for x in it.toks]
                sg = Seg(ids, True)
                self.item_seg[id(it)] = sg
                self.segs.append(sg)
                self.mark_prot(sg)
        self.exp_cache = {}

    def renamed(self, x):
        return x.k == 'id' and (x.t in self.full or (x.t in self.unq and not x.q))

    def new(self, s):
        self.syms.append(s)
        return len(self.syms) - 1

    def sym_of(self, x, unique=False):
        if self.renamed(x):
            key = ('ren', x.t)
        else:
            key = ('fix', shorten_num(x.t) if x.k == 'num' else x.t)
        sid = self.intern.get(key)
        if sid is None:
            s = Sym(key[0], key[1])
            s.isid = x.k == 'id'
            s.user_fn_macro = x.k == 'id' and x.t in self.fn_macros
            sid = self.intern[key] = self.new(s)
        if unique:
            s = Sym('par')
            s.ref = sid
            s.isid = True
            sid = self.new(s)
        return sid

    def protname(self, sid):
        """may this symbol be (or end in) the name of a function-like macro?"""
        s = self.syms[sid]
        if s.kind == 'fix':
            return s.isid and s.text not in KEYWORDS
        if s.kind == 'ren':
            return s.user_fn_macro
        return True  # generated macro / macro parameter: unknown -> conservative

    def mark_prot(self, sg):
        t = sg.toks
        n = len(t)
        op = self.intern.get(('fix', '('))
        cl = self.intern.get(('fix', ')'))
        for i in range(n - 1):
            if t[i + 1] == op and self.protname(t[i]):
                d, j = 0, i + 1
                while j < n:
                    if t[j] == op:
                        d += 1
                    elif t[j] == cl:
                        d -= 1
                        if d == 0:
                            break
                    j += 1
                for k in range(i + 1, min(j, n - 1) + 1):
                    sg.prot[k] = True

    def expand(self, sid):
        """base-token texts ('a' stands for a renamed identifier)"""
        r = self.exp_cache.get(sid)
        if r is None:
            s = self.syms[sid]
            if s.kind == 'fix':
                r = (s.text,)
            elif s.kind == 'mac':
                r = tuple(x for b in s.body.toks for x in self.expand(b))
            else:
                r = ('a',)
            self.exp_cache[sid] = r
        return r

    def is_class_u(self, key):
        st = []
        pair = {')': '(', ']': '[', '}': '{'}
        for sid in key:
            for t in self.expand(sid):
                if t in ('(', '[', '{'):
                    st.append(t)
                elif t in pair:
                    if not st or st[-1] != pair[t]:
                        return False
                    st.pop()
                elif t == ',' and not st:
                    return False
        return not st

    def all_segs(self):
        return self.segs + [self.syms[m].body for m in self.macros]


def occurrence_ok(mo, cu, starts_paren, origin, prot, prev):
    """may a token sequence be replaced by an object-like macro at this place?

    class U (cu): the sequence is bracket-balanced and has no top-level comma.  It may be replaced anywhere
      (also inside the argument list of something that might be a function-like macro: the argument stays one
      balanced argument), except that a sequence starting with '(' must not directly follow a possible
      function-like macro name (NAME X would no longer be an invocation of NAME).
    class C (everything else, e.g. 'for(int' or '+1]'): only in original code and only if the sequence does not
      start inside the parentheses of a call of a possible function-like macro (= any identifier that is not
      user-declared: a library function may be a macro).  prev is None at the start of a segment."""
    if cu:
        return not (starts_paren and (prev is None or mo.protname(prev)))
    return origin and not prot


def compress(mo, n1, log, max_len=400, picks=12):
    """greedy replacement of repeated token sequences by object-like macros (largest saving first).
    n1 = number of one-character names available."""
    syms = mo.syms
    DEF = len('#define ') + 1 + 1  # + name + body
    it_no = 0
    while True:
        it_no += 1
        segs = mo.all_segs()
        # --- current name-length estimate by frequency rank
        cnt = {}
        for sg in segs:
            for s in sg.toks:
                k = syms[s]
                if k.kind == 'par':
                    s = k.ref
                    k = syms[s]
                if k.kind != 'fix':
                    cnt[s] = cnt.get(s, 0) + 1
        for m in mo.macros:
            cnt[m] = cnt.get(m, 0) + 1
        order = sorted(cnt, key=lambda s: -cnt[s])
        est = {s: (1 if i < n1 else 2) for i, s in enumerate(order)}
        thr = cnt[order[n1 - 1]] if len(order) >= n1 else 0  # uses of the least frequent one-char symbol
        tx = {}

        def txt(sid):
            r = tx.get(sid)
            if r is None:
                k = syms[sid]
                rid = sid
                if k.kind == 'par':
                    rid = k.ref
                    k = syms[rid]
                r = tx[sid] = k.text if k.kind == 'fix' else 'A' * est.get(rid, 2)
            return r

        sepd = {}

        def sep(a, b):
            r = sepd.get((a, b))
            if r is None:
                r = sepd[(a, b)] = 1 if needs_space(txt(a), txt(b)) else 0
            return r

        # --- flatten (unique negative sentinel after every segment)
        flat, fprot, pos_seg = [], [], []
        for si, sg in enumerate(segs):
            flat.extend(sg.toks)
            fprot.extend(sg.prot)
            pos_seg.extend([si] * (len(sg.toks) + 1))
            flat.append(-1 - si)
            fprot.append(False)
        tl1 = {s_: len(txt(s_)) for s_ in set(flat) if s_ >= 0}
        # --- enumerate repeated n-grams, breadth first
        level = {}
        for i, s_ in enumerate(flat):
            if s_ >= 0:
                e = level.get((s_,))
                if e is None:
                    level[(s_,)] = [i]
                else:
                    e.append(i)
        tl_of = {}
        cands = []
        L = 1
        while level and L <= max_len:
            nxt = {}
            for key, occ in level.items():
                n_occ = len(occ)
                if n_occ < 2:
                    continue
                if L == 1:
                    tl = tl1[key[0]]
                else:
                    tl = tl_of[key[:-1]] + sep(key[-2], key[-1]) + tl1[key[-1]]
                tl_of[key] = tl
                opt = n_occ * (tl - 1) - (DEF + 1 + tl)  # optimistic saving (name of length 1)
                if opt > 0:
                    cands.append((opt, key, tl, occ))
                for i in occ:
                    s2 = flat[i + L]
                    if s2 >= 0:
                        k2 = key + (s2,)
                        e = nxt.get(k2)
                        if e is None:
                            nxt[k2] = [i]
                        else:
                            e.append(i)
            level = nxt
            L += 1
        cands.sort(key=lambda c: -c[0])

        def evaluate(key, tl, occ):
            cu = mo.is_class_u(key)
            starts_paren = mo.expand(key[0])[0] == '('
            L = len(key)
            valid = []
            last_end = -1
            for i in occ:
                if i < last_end:
                    continue
                pv = flat[i - 1] if i > 0 and flat[i - 1] >= 0 else None
                if not occurrence_ok(mo, cu, starts_paren, segs[pos_seg[i]].origin, fprot[i], pv):
                    continue
                valid.append(i)
                last_end = i + L
            if len(valid) < 2:
                return None
            res = None
            for nl in (1, 2):
                dummy = 'A' * nl
                sv = 0
                for i in valid:
                    pv = flat[i - 1] if i > 0 and flat[i - 1] >= 0 else None
                    nx = flat[i + L] if flat[i + L] >= 0 else None
                    before = tl + (sep(pv, key[0]) if pv is not None else 0) + (sep(key[-1], nx) if nx is not None else 0)
                    after = nl
                    if pv is not None and needs_space(txt(pv), dummy):
                        after += 1
                    if nx is not None and needs_space(dummy, txt(nx)):
                        after += 1
                    sv += before - after
                sv -= DEF + nl + tl
                if nl == 1 and len(order) >= n1:
                    if len(valid) + 1 <= thr:
                        continue
                    sv -= thr  # the least frequent one-char symbol moves to two chars
                if res is None or sv > res:
                    res = sv
            if res is None or res <= 0:
                return None
            return res, valid

        # --- exact evaluation, best first; then more picks that do not interfere with the ones taken
        evaluated = []
        best = None
        ci = 0
        while ci < len(cands):
            opt, key, tl, occ = cands[ci]
            if best is not None and opt <= best:
                break
            ci += 1
            r = evaluate(key, tl, occ)
            if r is not None:
                evaluated.append((r[0], key, r[1]))
                if best is None or r[0] > best:
                    best = r[0]
        if best is None:
            break
        evaluated.sort(key=lambda e: -e[0])
        taken = bytearray(len(flat))
        chosen = []

        def try_take(sv, key, valid):
            L = len(key)
            for i in valid:
                if taken[i] or taken[i + L - 1] or any(taken[i:i + L]):
                    return False
            for i in valid:
                taken[i:i + L] = b'\x01' * L
            chosen.append((sv, key, valid))
            return True

        for sv, key, valid in evaluated:
            if len(chosen) >= picks:
                break
            if sv * 2 >= best:
                try_take(sv, key, valid)
        budget = 400
        while ci < len(cands) and len(chosen) < picks and budget > 0:
            opt, key, tl, occ = cands[ci]
            ci += 1
            if opt * 2 < best:
                break
            budget -= 1
            if any(taken[i] for i in occ):
                continue
            r = evaluate(key, tl, occ)
            if r is not None and r[0] * 2 >= best:
                try_take(r[0], key, r[1])
        # --- replace
        repl = {}
        for sv, key, valid in chosen:
            L = len(key)
            ms = Sym('mac')
            ms.isid = True
            mid = mo.new(ms)
            ms.body = Seg(list(key), False)
            ms.body.prot = [True] * L
            mo.macros.append(mid)
            for i in valid:
                repl[i] = (L, mid)
            if len(mo.macros) % 25 == 0 or len(mo.macros) <= 3:
                log('  macro %3d: saves ~%4d bytes, %3d uses, %2d tokens: %s' % (
                    len(mo.macros), sv, len(valid), L,
                    ' '.join(mo.expand(k)[0] if len(mo.expand(k)) == 1 else '..' for k in key)[:70]))
        base = 0
        for si, sg in enumerate(segs):
            n = len(sg.toks)
            nt, np_ = [], []
            i = 0
            while i < n:
                r = repl.get(base + i)
                if r is None:
                    nt.append(sg.toks[i])
                    np_.append(sg.prot[i])
                    i += 1
                else:
                    nt.append(r[1])
                    np_.append(sg.prot[i])
                    i += r[0]
            sg.toks, sg.prot = nt, np_
            base += n + 1
    log('compress: %d macros in %d rounds' % (len(mo.macros), it_no))


def reuse_pass(mo, log):
    """use existing macros wherever their (current) body occurs again, e.g. inside other macro bodies"""
    total = 0
    for rnd in range(3):
        changed = 0
        for m in list(mo.macros):
            body = mo.syms[m].body
            key = tuple(body.toks)
            L = len(key)
            cu = mo.is_class_u(key)
            starts_paren = mo.expand(key[0])[0] == '('
            for sg in mo.all_segs():
                if sg is body or len(sg.toks) < L:
                    continue
                t = sg.toks
                if key[0] not in t:
                    continue
                nt, np_ = [], []
                i, n, hit = 0, len(t), 0
                while i < n:
                    if t[i] == key[0] and tuple(t[i:i + L]) == key and occurrence_ok(
                            mo, cu, starts_paren, sg.origin, sg.prot[i], nt[-1] if nt else None):
                        nt.append(m)
                        np_.append(sg.prot[i])
                        i += L
                        hit += 1
                    else:
                        nt.append(t[i])
                        np_.append(sg.prot[i])
                        i += 1
                if hit:
                    sg.toks, sg.prot = nt, np_
                    changed += hit
        total += changed
        if not changed:
            break
    mo.exp_cache.clear()
    log('reuse pass: %d additional uses of existing macros' % total)


def assign_names(mo, pool):
    syms = mo.syms
    cnt = {}
    for sg in mo.all_segs():
        for s in sg.toks:
            k = syms[s]
            if k.kind == 'par':
                s = k.ref
                k = syms[s]
            if k.kind != 'fix':
                cnt[s] = cnt.get(s, 0) + 1
    for m in mo.macros:
        cnt[m] = cnt.get(m, 0) + 1
    for it in mo.items:  # names that only occur in directives
        ts = []
        if it.kind == 'define':
            ts = [it.name] + (it.params or [])
        elif it.kind == 'cond':
            ts = it.toks
        for x in ts:
            if mo.renamed(x):
                s = mo.sym_of(x)
                cnt[s] = cnt.get(s, 0) + 1
    order = sorted(cnt, key=lambda s: (-cnt[s], s))
    if len(order) > len(pool):
        raise SystemExit('name pool too small')
    return {s: pool[i] for i, s in enumerate(order)}


def macro_block_positions(items):
    """indices of the items before which the block of generated #defines is emitted: before the first code
    token outside any #if group, and (only if code occurs earlier inside #if groups) also before the first code
    token of each such branch.  A repeated block is a token-identical redefinition, which is legal."""
    pos = set()
    stack = []  # one flag per open #if group: block already emitted in the current branch
    for i, it in enumerate(items):
        if it.kind == 'cond':
            if it.name in ('if', 'ifdef', 'ifndef'):
                stack.append(False)
            elif it.name in ('elif', 'else', 'elifdef', 'elifndef') and stack:
                stack[-1] = False
            elif it.name == 'endif' and stack:
                stack.pop()
        elif it.kind == 'code':
            if not stack:
                pos.add(i)
                break
            if not any(stack):
                pos.add(i)
                stack[-1] = True
    return pos


def emit_final(mo, names, max_line):
    syms = mo.syms

    def tx(sid):
        s = syms[sid]
        if s.kind == 'par':
            sid = s.ref
            s = syms[sid]
        return s.text if s.kind == 'fix' else names[sid]

    def tname(x):
        return names[mo.sym_of(x)] if mo.renamed(x) else (shorten_num(x.t) if x.k == 'num' else x.t)

    lines = []
    buf = []  # texts of the pending code tokens

    def flush():
        if not buf:
            return
        cur, prev = '', None
        for t in buf:
            s = ' ' if prev is not None and needs_space(prev, t) else ''
            if len(cur) + len(s) + len(t) > max_line and cur:
                lines.append(cur)
                cur, s = '', ''
            cur += s + t
            prev = t
        lines.append(cur)
        del buf[:]

    def defline(head, body):
        s = head
        if body and (head[-1] != ')' or needs_space(')', body[0])):
            s += ' '
        s += join_tokens(body)
        if len(s) > max_line:
            raise SystemExit('a #define line is longer than --max-line')
        lines.append(s)

    emit_at = macro_block_positions(mo.items)
    for idx, it in enumerate(mo.items):
        if idx in emit_at:
            flush()
            for m in mo.macros:
                lines.append('#define ' + names[m] + ' ' + join_tokens([tx(s) for s in syms[m].body.toks]))
        if it.kind == 'code':
            buf.extend(tx(s) for s in mo.item_seg[id(it)].toks)
            continue
        flush()
        if it.kind == 'include':
            lines.append('#include' + it.raw)
        elif it.kind == 'pragma':
            lines.append(it.raw)
        elif it.kind == 'cond':
            s = '#' + it.name
            if it.toks:
                s += ' ' + join_tokens([tname(x) for x in it.toks])
            lines.append(s)
        elif it.kind == 'define':
            head = '#define ' + tname(it.name)
            if it.params is not None:
                head += '(' + ','.join(tname(p) for p in it.params) + ')'
            body = [tx(s) for s in mo.item_seg[id(it)].toks]
            if it.params is None:
                lines.append(head + ' ' + join_tokens(body) if body else head)
            else:
                defline(head, body)
    flush()
    return '\n'.join(lines) + '\n'


def inline_macro(mo, mid):
    body = mo.syms[mid].body.toks
    mo.macros.remove(mid)
    for sg in mo.all_segs():
        if mid in sg.toks:
            nt, np_ = [], []
            for s, p in zip(sg.toks, sg.prot):
                if s == mid:
                    nt += body
                    np_ += [p] * len(body)
                else:
                    nt.append(s)
                    np_.append(p)
            sg.toks, sg.prot = nt, np_
    mo.exp_cache.clear()


def prune(mo, pool, max_line, log):
    """inline macros that do not pay with the final names"""
    for rnd in range(4):
        names = assign_names(mo, pool)
        size = len(emit_final(mo, names, max_line))
        changed = 0
        for mid in list(mo.macros):
            saved = ([list(sg.toks) for sg in mo.all_segs()], [list(sg.prot) for sg in mo.all_segs()], list(mo.macros))
            segs_before = mo.all_segs()
            inline_macro(mo, mid)
            n2 = assign_names(mo, pool)
            s2 = len(emit_final(mo, n2, max_line))
            if s2 < size:
                size = s2
                changed += 1
            else:
                mo.macros = saved[2]
                for sg, t, p in zip(segs_before, saved[0], saved[1]):
                    sg.toks, sg.prot = t, p
                mo.exp_cache.clear()
        log('prune round %d: inlined %d macros, size %d' % (rnd, changed, size))
        if not changed:
            break


# ----------------------------------------------------------------------------
# verification
# ----------------------------------------------------------------------------
def pp_tokens(ctx, cc, opt, path):
    """-> (tokens of the main file, text of everything that comes from other files)"""
    rc, out, err = ctx.run([cc, '-std=' + ctx.std, opt, '-E', '-x', 'c++', path])
    if rc:
        return None, err
    res = []
    hdr = []
    main = False
    for line in out.split('\n'):
        m = re.match(r'#\s*(?:line\s+)?\d+\s+"((?:[^"\\]|\\.)*)"', line)
        if m:
            if (m.group(1) == path) != main:
                main = not main
                hdr.append('<main file>' if main else '</main file>')
            continue
        if main:
            res.extend((k, t) for k, t, _ in lex(line))
        elif line.strip():
            hdr.append(line)
    return res, hdr


def verify_pp(ctx, mo, names, p_orig, p_min):
    ok = True
    report = []
    full, unq = mo.full, mo.unq
    ren = {}
    for key, sid in mo.intern.items():
        if key[0] == 'ren':
            ren[key[1]] = names.get(sid)
    for cc in ctx.ccs:
        for opt in ('-O2', '-O0'):
            a = pp_tokens(ctx, cc, opt, p_orig)
            b = pp_tokens(ctx, cc, opt, p_min)
            if a[0] is None or b[0] is None:
                report.append('%s %s -E: preprocessing FAILED: %s' % (cc, opt, (a[1] if a[0] is None else b[1])[:500]))
                ok = False
                continue
            (ta, ha), (tb, hb) = a, b
            if ha != hb:  # same tokens with different spacing? compare token-wise
                ha = [t for l in ha for _, t, _ in lex(l)]
                hb = [t for l in hb for _, t, _ in lex(l)]
            ma = []
            prev = None
            for k, t in ta:
                if k == 'id' and (t in full or (t in unq and prev not in ('.', '->', '::'))):
                    ma.append((k, ren[t] if ren.get(t) is not None else '?unmapped?' + t))
                elif k == 'num':
                    ma.append((k, shorten_num(t)))
                else:
                    ma.append((k, t))
                prev = t
            mb = [(k, shorten_num(t) if k == 'num' else t) for k, t in tb]
            same = ma == mb and ha == hb
            msg = '%s %s -E: %d / %d tokens from the main file, %d / %d lines from headers: %s' % (
                cc, opt, len(ma), len(mb), len(ha), len(hb),
                'IDENTICAL (main file after applying the rename map, headers verbatim)' if same else 'DIFFERENT')
            if not same:
                ok = False
                if ha != hb:
                    msg += '\n   header part differs'
                for i, (x, y) in enumerate(zip(ma, mb)):
                    if x != y:
                        msg += '\n   first difference at token %d: %r vs %r; context %s' % (
                            i, x, y, ' '.join(t for _, t in mb[max(0, i - 8):i + 8]))
                        break
                else:
                    if len(ma) != len(mb):
                        msg += '\n   lengths differ: %d vs %d' % (len(ma), len(mb))
            report.append(msg)
    return ok, report


def norm_asm(text):
    lines = [l for l in text.split('\n') if not re.match(r'\s*\.(file|ident)\b', l)]
    defined = []
    seen = set()

    def add(nm):
        if nm not in seen and not nm.startswith('.L') and not nm.startswith('L'):
            seen.add(nm)
            defined.append(nm)

    for l in lines:
        m = re.match(r'^([A-Za-z_.$][\w.$]*):', l)
        if m:
            add(m.group(1))
        m = re.match(r'\s*\.(?:comm|lcomm|local|set)\s+([A-Za-z_.$][\w.$]*)', l)
        if m:
            add(m.group(1))
    raw = '\n'.join(lines)
    if not defined:
        return raw, raw, 0
    alt = sorted(defined, key=len, reverse=True)
    rx = re.compile(r'(?<![\w$])(' + '|'.join(re.escape(a) for a in alt) + r')(?![\w])')
    order = {}

    def sub(m):
        nm = m.group(1)
        if nm not in order:
            order[nm] = 'S%d' % len(order)
        return order[nm]

    return raw, rx.sub(sub, raw), len(order)


def strip_asm(text):
    return '\n'.join(l for l in text.split('\n') if not re.match(r'\s*\.(file|ident)\b', l))


def verify_bin(ctx, p_orig, p_min):
    ok = True
    report = []
    for ci, cc in enumerate(ctx.ccs):
        mingw = 'mingw' in cc
        for opt in ('-O2',):  # -O0 code depends on the line layout (jumps are kept per source line), so it is not compared
            ra = strip_asm(asm_of(ctx, cc, opt, p_orig, 'orig'))
            rb = strip_asm(asm_of(ctx, cc, opt, p_min, 'min'))
            la, lb = ra.split('\n'), rb.split('\n')
            same = ra == rb
            msg = '%s %s -S: %d / %d asm lines, md5 without .file/.ident lines %s / %s: ' % (
                cc, opt, len(la), len(lb), hashlib.md5(ra.encode()).hexdigest(), hashlib.md5(rb.encode()).hexdigest())
            if same:
                msg += 'BYTE-IDENTICAL'
            else:
                ok = False
                na, nb = norm_asm(ra)[1], norm_asm(rb)[1]
                msg += 'DIFFERENT (%d lines; %s after renaming file-defined symbols to S<k>)' % (
                    sum(1 for x, y in zip(la, lb) if x != y) + abs(len(la) - len(lb)),
                    'identical' if na == nb else 'still different')
                for i, (x, y) in enumerate(zip(la, lb)):
                    if x != y:
                        msg += '\n   first difference at line %d: %r vs %r' % (i, x, y)
                        break
            report.append(msg)
        exes = []
        for tag in ('orig', 'min'):
            sfile = ctx.path('%s_%s_O2.s' % (tag, re.sub(r'\W', '', os.path.basename(cc))))
            exe = ctx.path('v%d_%s.exe' % (ci, tag))
            extra = ['-s'] + (['-Wl,--no-insert-timestamp'] if mingw else ['-Wl,--build-id=none'])
            rc, out, err = ctx.run([cc, '-O2', '-std=' + ctx.std, '-x', 'assembler', sfile, '-o', exe] + extra)
            if rc:
                report.append('%s link FAILED for %s: %s' % (cc, tag, err[:800]))
                ok = False
                break
            exes.append(open(exe, 'rb').read())
        if len(exes) == 2:
            ea, eb = exes
            report.append('%s -O2 executable linked with -s: %d / %d bytes, md5 %s / %s: %s' % (
                cc, len(ea), len(eb), hashlib.md5(ea).hexdigest(), hashlib.md5(eb).hexdigest(),
                'BYTE-IDENTICAL' if ea == eb else 'DIFFERENT'))
            if ea != eb:
                ok = False
    return ok, report


# ----------------------------------------------------------------------------
def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('src')
    ap.add_argument('out')
    ap.add_argument('--cc', action='append', help='compiler(s) used as oracle and for verification '
                                                 '(default: g++ and x86_64-w64-mingw32-g++ if installed)')
    ap.add_argument('--std', default='gnu++20')
    ap.add_argument('--max-line', type=int, default=3000)
    ap.add_argument('--keep', action='append', default=[], help='identifier that must keep its spelling')
    ap.add_argument('--no-macros', action='store_true', help='rename only, no token-sequence macros')
    ap.add_argument('--no-verify', action='store_true')
    ap.add_argument('--map', help='write the rename map / macro table to this file')
    ap.add_argument('--tmp', help='scratch directory (default: <out>.tmp)')
    ap.add_argument('-q', '--quiet', action='store_true')
    a = ap.parse_args()

    ccs = a.cc or [c for c in ('g++', 'x86_64-w64-mingw32-g++') if shutil.which(c)]
    if not ccs:
        raise SystemExit('no compiler found')
    tmp = a.tmp or (os.path.abspath(a.out) + '.tmp')
    os.makedirs(tmp, exist_ok=True)
    ctx = Ctx(ccs, a.std, tmp, not a.quiet)
    text = open(a.src, encoding='ascii').read()
    items = parse(text)

    p_orig = ctx.write('readable.cpp', text)
    idents = set()
    for it, toks in all_token_lists(items):
        idents.update(x.t for x in toks if x.k == 'id')
        if it.kind == 'define':
            idents.add(it.name.t)
            idents.update(p.t for p in it.params or [] if p.k == 'id')
    keep = forced_keep(items, a.keep)
    hdr_idents, hdr_macros = header_info(ctx, items)
    dead = dead_items(ctx, items)
    if dead:
        dk = {x.t for i in dead for x in items[i].toks if x.k == 'id'} & (hdr_idents | hdr_macros) - KEYWORDS
        ctx.log('note: %d code block(s) are inactive for every compiler; identifiers used there that also occur in '
                'the headers keep their spelling: %s' % (len(dead), ' '.join(sorted(dk - keep))))
        keep |= dk
    contrib = (symbol_contributors(ctx, p_orig) & idents) - KEYWORDS
    ctx.log('identifiers that are part of assembler symbol names (kept): ' + ' '.join(sorted(contrib - keep)))
    keep |= contrib
    cands = {x for x in idents if x not in KEYWORDS and x not in keep}
    ctx.log('%d bytes, %d distinct identifiers, %d rename candidates' % (len(text), len(idents), len(cands)))

    full, unq = oracle_user_declared(ctx, items, cands, hdr_idents | hdr_macros)
    kept = sorted(idents - full - unq - KEYWORDS)
    ctx.log('renamed: %d everywhere, %d unqualified-only (%s); kept: %d' % (len(full), len(unq), ' '.join(sorted(unq)), len(kept)))
    ctx.log('kept identifiers: ' + ' '.join(kept))

    forbidden = (idents - full) | hdr_macros | KEYWORDS
    mo = Model(items, full, unq)
    need = len(full) + len(unq) + 600
    pool = oracle_pool(ctx, items, forbidden, need)
    n1 = sum(1 for p_ in pool if len(p_) == 1)
    ctx.log('name pool: %d names, %d of one character' % (len(pool), n1))

    if not a.no_macros:
        compress(mo, n1, ctx.log)
        reuse_pass(mo, ctx.log)
        prune(mo, pool, a.max_line, ctx.log)
    names = assign_names(mo, pool)
    out = emit_final(mo, names, a.max_line)
    assert all(ord(c) < 128 for c in out) and '\r' not in out
    assert max(len(l) for l in out.split('\n')) <= a.max_line
    p_min = ctx.write('minified.cpp', out)
    blk = min(macro_block_positions(items) or [0])
    late = [it.raw for it in items[blk:] if it.kind == 'include']
    if late and mo.macros:
        ctx.log('note: #include %s comes after the generated macros; harmless only if the header was already '
                'included before (checked below: the header part of the -E output must not change)' % ' '.join(late))
    ctx.log('minified: %d bytes (%d lines, longest %d), %d macros' % (
        len(out), out.count('\n'), max(len(l) for l in out.split('\n')), len(mo.macros)))

    if a.map:
        with open(a.map, 'w') as f:
            for key, sid in sorted(mo.intern.items(), key=lambda kv: kv[0][1]):
                if key[0] == 'ren' and sid in names:
                    f.write('%s\t%s%s\n' % (key[1], names[sid], '\t(unqualified uses only)' if key[1] in unq else ''))
            f.write('# kept: ' + ' '.join(kept) + '\n')
            for m in mo.macros:
                f.write('#macro %s\t%s\n' % (names[m], ' '.join(mo.expand(m))))

    ok = True
    if not a.no_verify:
        ok1, rep1 = verify_pp(ctx, mo, names, p_orig, p_min)
        for r in rep1:
            print('VERIFY ' + r, flush=True)
        ok2, rep2 = verify_bin(ctx, p_orig, p_min)
        for r in rep2:
            print('VERIFY ' + r, flush=True)
        ok = ok1 and ok2
        print('VERIFY ' + ('PASSED' if ok else 'FAILED'))
    if ok:
        with open(a.out, 'w', newline='\n') as f:
            f.write(out)
        print('%s: %d bytes -> %s: %d bytes, md5 %s%s' % (a.src, len(text), a.out, len(out),
                                                       hashlib.md5(out.encode()).hexdigest(),
                                                       '' if not a.no_verify else ' (NOT VERIFIED)'))
        return 0
    with open(a.out + '.rejected', 'w', newline='\n') as f:
        f.write(out)
    print('verification failed; candidate left in %s.rejected, %s not written' % (a.out, a.out))
    return 1


if __name__ == '__main__':
    sys.exit(main())
