"""Experiment 3: memorization vs generalization at the level of the pretraining data.

(a) Train/test loss gap. Per-token loss on documents from the SlimPajama
    TRAIN split versus the SlimPajama TEST split (same distribution, matched by
    RedPajama source). Spectra models were trained on a 300B-token subset of
    SlimPajama's train split (627B tokens), so roughly half of a random train
    document's chance of having been seen; the gap is therefore a diluted but
    model-comparable memorization signal. Larger gap = more memorization of
    seen data relative to generalization to unseen data from the same
    distribution. Spectra's paper reports TriLM 3.9B is worse than FloatLM 3.9B
    in-distribution yet comparable out of distribution, which predicts a
    smaller gap for TriLM; this experiment tests that directly.
(b) Verbatim recall of highly duplicated public-domain texts: greedy
    continuation of a 24-token prefix, scored by the number of exactly
    reproduced tokens (out of 24), plus the log-prob of the true continuation.

Output: results/memgap/<tag>.json
"""
from __future__ import annotations

import argparse
import os
import time
from pathlib import Path

import numpy as np
import pandas as pd
import torch
import torch.nn.functional as F

import common as C

DATA = Path(os.environ.get("THESIS_DATA", "/tmp/claude-0/-home-user/b3254748-8fab-53a7-9b3f-cd840dc725a3/scratchpad/thesis_data"))

FAMOUS = {
    "gettysburg": "Four score and seven years ago our fathers brought forth on this continent, a new nation, conceived in Liberty, and dedicated to the proposition that all men are created equal. Now we are engaged in a great civil war, testing whether that nation, or any nation so conceived and so dedicated, can long endure.",
    "us_preamble": "We the People of the United States, in Order to form a more perfect Union, establish Justice, insure domestic Tranquility, provide for the common defence, promote the general Welfare, and secure the Blessings of Liberty to ourselves and our Posterity, do ordain and establish this Constitution for the United States of America.",
    "declaration": "When in the Course of human events, it becomes necessary for one people to dissolve the political bands which have connected them with another, and to assume among the powers of the earth, the separate and equal station to which the Laws of Nature and of Nature's God entitle them, a decent respect to the opinions of mankind requires that they should declare the causes which impel them to the separation.",
    "mit_license": "Permission is hereby granted, free of charge, to any person obtaining a copy of this software and associated documentation files (the \"Software\"), to deal in the Software without restriction, including without limitation the rights to use, copy, modify, merge, publish, distribute, sublicense, and/or sell copies of the Software, and to permit persons to whom the Software is furnished to do so, subject to the following conditions:",
    "apache_header": "Licensed under the Apache License, Version 2.0 (the \"License\"); you may not use this file except in compliance with the License. You may obtain a copy of the License at http://www.apache.org/licenses/LICENSE-2.0 Unless required by applicable law or agreed to in writing, software distributed under the License is distributed on an \"AS IS\" BASIS, WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.",
    "gpl_warranty": "This program is free software: you can redistribute it and/or modify it under the terms of the GNU General Public License as published by the Free Software Foundation, either version 3 of the License, or (at your option) any later version. This program is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.",
    "lorem": "Lorem ipsum dolor sit amet, consectetur adipiscing elit, sed do eiusmod tempor incididunt ut labore et dolore magna aliqua. Ut enim ad minim veniam, quis nostrud exercitation ullamco laboris nisi ut aliquip ex ea commodo consequat.",
    "genesis": "In the beginning God created the heaven and the earth. And the earth was without form, and void; and darkness was upon the face of the deep. And the Spirit of God moved upon the face of the waters. And God said, Let there be light: and there was light.",
    "psalm23": "The LORD is my shepherd; I shall not want. He maketh me to lie down in green pastures: he leadeth me beside the still waters. He restoreth my soul: he leadeth me in the paths of righteousness for his name's sake.",
    "pledge": "I pledge allegiance to the Flag of the United States of America, and to the Republic for which it stands, one Nation under God, indivisible, with liberty and justice for all.",
    "hamlet": "To be, or not to be, that is the question: Whether 'tis nobler in the mind to suffer The slings and arrows of outrageous fortune, Or to take arms against a sea of troubles And by opposing end them.",
    "dickens": "It was the best of times, it was the worst of times, it was the age of wisdom, it was the age of foolishness, it was the epoch of belief, it was the epoch of incredulity, it was the season of Light, it was the season of Darkness.",
    "mary_lamb": "Mary had a little lamb, its fleece was white as snow; And everywhere that Mary went, the lamb was sure to go. It followed her to school one day, which was against the rule; It made the children laugh and play to see a lamb at school.",
    "twinkle": "Twinkle, twinkle, little star, How I wonder what you are! Up above the world so high, Like a diamond in the sky. When the blazing sun is gone, When he nothing shines upon, Then you show your little light, Twinkle, twinkle, all the night.",
    "lords_prayer": "Our Father which art in heaven, Hallowed be thy name. Thy kingdom come. Thy will be done in earth, as it is in heaven. Give us this day our daily bread. And forgive us our debts, as we forgive our debtors. And lead us not into temptation, but deliver us from evil.",
    "john316": "For God so loved the world, that he gave his only begotten Son, that whosoever believeth in him should not perish, but have everlasting life. For God sent not his Son into the world to condemn the world; but that the world through him might be saved.",
    "ecclesiastes": "To every thing there is a season, and a time to every purpose under the heaven: A time to be born, and a time to die; a time to plant, and a time to pluck up that which is planted; A time to kill, and a time to heal; a time to break down, and a time to build up;",
    "first_amendment": "Congress shall make no law respecting an establishment of religion, or prohibiting the free exercise thereof; or abridging the freedom of speech, or of the press; or the right of the people peaceably to assemble, and to petition the Government for a redress of grievances.",
    "article1": "All legislative Powers herein granted shall be vested in a Congress of the United States, which shall consist of a Senate and House of Representatives. The House of Representatives shall be composed of Members chosen every second Year by the People of the several States,",
    "fdr_infamy": "Yesterday, December 7, 1941 - a date which will live in infamy - the United States of America was suddenly and deliberately attacked by naval and air forces of the Empire of Japan. The United States was at peace with that Nation and, at the solicitation of Japan, was still in conversation with its Government and its Emperor looking toward the maintenance of peace in the Pacific.",
    "pride_prejudice": "It is a truth universally acknowledged, that a single man in possession of a good fortune, must be in want of a wife. However little known the feelings or views of such a man may be on his first entering a neighbourhood, this truth is so well fixed in the minds of the surrounding families, that he is considered the rightful property of some one or other of their daughters.",
    "moby_dick": "Call me Ishmael. Some years ago - never mind how long precisely - having little or no money in my purse, and nothing particular to interest me on shore, I thought I would sail about a little and see the watery part of the world. It is a way I have of driving off the spleen and regulating the circulation.",
    "raven": "Once upon a midnight dreary, while I pondered, weak and weary, Over many a quaint and curious volume of forgotten lore - While I nodded, nearly napping, suddenly there came a tapping, As of some one gently rapping, rapping at my chamber door.",
    "sonnet18": "Shall I compare thee to a summer's day? Thou art more lovely and more temperate: Rough winds do shake the darling buds of May, And summer's lease hath all too short a date; Sometime too hot the eye of heaven shines, And often is his gold complexion dimm'd;",
    "bsd_license": "Redistribution and use in source and binary forms, with or without modification, are permitted provided that the following conditions are met: 1. Redistributions of source code must retain the above copyright notice, this list of conditions and the following disclaimer.",
    "mit_warranty": "THE SOFTWARE IS PROVIDED \"AS IS\", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER LIABILITY,",
    "zen_python": "Beautiful is better than ugly. Explicit is better than implicit. Simple is better than complex. Complex is better than complicated. Flat is better than nested. Sparse is better than dense. Readability counts. Special cases aren't special enough to break the rules.",
    "humpty": "Humpty Dumpty sat on a wall, Humpty Dumpty had a great fall. All the king's horses and all the king's men Couldn't put Humpty together again. Jack and Jill went up the hill To fetch a pail of water; Jack fell down and broke his crown, And Jill came tumbling after.",
    "jfk_ask_not": "And so, my fellow Americans: ask not what your country can do for you - ask what you can do for your country. My fellow citizens of the world: ask not what America will do for you, but what together we can do for the freedom of man.",
    "tale_two_cities_end": "It is a far, far better thing that I do, than I have ever done; it is a far, far better rest that I go to than I have ever known.",
}


def sample_docs(n: int, seed: int = 0) -> tuple[list[str], list[str], list[str]]:
    test = pd.read_parquet(DATA / "slimpj6b_test.parquet")
    train = pd.read_parquet(DATA / "slimpj6b_train00.parquet", columns=["text", "meta"])
    src = lambda df: df["meta"].map(lambda m: m["redpajama_set_name"] if isinstance(m, dict) else str(m))
    test = test.assign(src=src(test)); train = train.assign(src=src(train))
    test = test[test.text.str.len() > 400].sample(n=n, random_state=seed)
    picks = []
    for s, cnt in test.src.value_counts().items():  # match the source mix of the test sample
        pool = train[(train.src == s) & (train.text.str.len() > 400)]
        picks.append(pool.sample(n=min(cnt, len(pool)), random_state=seed))
    train = pd.concat(picks)
    return test.text.tolist(), train.text.tolist(), test.src.tolist() + train.src.tolist()


@torch.no_grad()
def doc_losses(model, tok, texts: list[str], max_tok: int, bs: int) -> list[float]:
    dev = next(model.parameters()).device
    enc = [tok(t, add_special_tokens=False)["input_ids"][:max_tok] for t in texts]
    out = [None] * len(enc)
    order = sorted(range(len(enc)), key=lambda i: len(enc[i]))
    for b in range(0, len(order), bs):
        idx = order[b:b + bs]
        L = max(len(enc[i]) for i in idx)
        ids = torch.full((len(idx), L), tok.pad_token_id); att = torch.zeros_like(ids)
        for j, i in enumerate(idx):
            ids[j, :len(enc[i])] = torch.tensor(enc[i]); att[j, :len(enc[i])] = 1
        logits = model(input_ids=ids.to(dev), attention_mask=att.to(dev)).logits.float()
        nll = F.cross_entropy(logits[:, :-1].transpose(1, 2), ids[:, 1:].to(dev), reduction="none").cpu()
        m = att[:, 1:].float()
        for j, i in enumerate(idx):
            out[i] = float((nll[j] * m[j]).sum() / m[j].sum())
    return out


@torch.no_grad()
def verbatim(model, tok, prefix_tok: int = 24, cont_tok: int = 24) -> dict:
    dev = next(model.parameters()).device
    res = {}
    for k, text in FAMOUS.items():
        ids = tok(text, add_special_tokens=False)["input_ids"]
        pre, gold = ids[:prefix_tok], ids[prefix_tok:prefix_tok + cont_tok]
        x = torch.tensor([pre], device=dev)
        gen = []
        for _ in range(len(gold)):  # greedy, no cache needed for these lengths
            nxt = int(model(input_ids=x).logits[0, -1].argmax())
            gen.append(nxt); x = torch.cat([x, torch.tensor([[nxt]], device=dev)], 1)
        match = 0
        for g, h in zip(gold, gen):
            if g != h:
                break
            match += 1
        full = torch.tensor([pre + gold], device=dev)
        lp = F.log_softmax(model(input_ids=full).logits[0, :-1].float(), -1)
        tok_lp = lp[len(pre) - 1:].gather(-1, full[0, len(pre):, None]).squeeze(-1)
        tf_top1 = (lp[len(pre) - 1:].argmax(-1) == full[0, len(pre):])
        gold_lp = float(tok_lp.sum())
        res[k] = {"exact_prefix_match": match, "n": len(gold), "gold_logp": gold_lp,
                  "gold_logp_per_tok": gold_lp / max(1, len(gold)),
                  "tok_logp": [round(float(x), 4) for x in tok_lp],
                  "tf_top1": [bool(x) for x in tf_top1],
                  "greedy": tok.decode(gen)}
    return res


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--family", required=True, choices=["tri", "float", "quant", "ternptq"])
    ap.add_argument("--size", required=True)
    ap.add_argument("--bits", type=int, default=None)
    ap.add_argument("--revision", default=None)
    ap.add_argument("--n_docs", type=int, default=400)
    ap.add_argument("--max_tok", type=int, default=512)
    ap.add_argument("--bs", type=int, default=8)
    ap.add_argument("--purge", action="store_true")
    ap.add_argument("--out", default=str(C.RESULTS / "memgap"))
    a = ap.parse_args()
    C.set_threads()
    tag = C.model_tag(a.family, a.size, a.bits, a.revision)
    path = Path(a.out) / f"{tag}.json"
    if path.exists():
        print(f"[skip] {path} exists"); return
    t0 = time.time()
    test, train, srcs = sample_docs(a.n_docs)
    model, tok = C.load(a.family, a.size, a.bits, a.revision)
    res = {"tag": tag, "family": a.family, "size": a.size, "bits": a.bits, "revision": a.revision,
           "test_loss": doc_losses(model, tok, test, a.max_tok, a.bs),
           "train_loss": doc_losses(model, tok, train, a.max_tok, a.bs),
           "src_test": srcs[:len(test)], "src_train": srcs[len(test):],
           "verbatim": verbatim(model, tok)}
    res["seconds"] = round(time.time() - t0, 1)
    C.write_json(path, res)
    print(f"[done] {tag}: test {np.mean(res['test_loss']):.3f} train {np.mean(res['train_loss']):.3f} "
          f"in {res['seconds']}s", flush=True)
    rid = C.repo_id(a.family, a.size, a.bits, ckpt=a.revision is not None)
    C.free(model, purge_cache_for=rid if a.purge else None)


if __name__ == "__main__":
    main()
