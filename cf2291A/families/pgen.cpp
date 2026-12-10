// Parametric generator CLI.   usage:  pgen SEED N FAMILY [key=value ...]     (FAMILY 40..79 = preset, 0 = defaults)
//                                     pgen list                             (preset ids and names)
// Example (a "digital twin" of a judge test whose probed features are known):
//   pgen 7 500 0 pMode=1 mAbs=1200 wMode=1 wFrac=0.1 pinP=0.05 hMode=2 hSigma=0.4 mlo=1.08 mhi=1.08 > twin.txt
#include "genfam.h"
int main(int argc, char **argv) {
    using namespace genfam;
    if (argc >= 2 && std::string(argv[1]) == "list") { for (int f = 40; f < 200; f++) { Params P; if (preset(f, P)) printf("%d %s\n", f, P.name.c_str()); } return 0; }
    if (argc < 4) { fprintf(stderr, "usage: pgen SEED N FAMILY [key=value ...] | pgen list\n"); return 2; }
    int seed = atoi(argv[1]), n = atoi(argv[2]), fam = atoi(argv[3]);
    Params P; if (fam != 0 && !preset(fam, P)) { fprintf(stderr, "unknown family %d\n", fam); return 2; }
    for (int i = 4; i < argc; i++) { std::string a = argv[i]; size_t e = a.find('='); if (e == std::string::npos || !setParam(P, a.substr(0, e), a.substr(e + 1))) { fprintf(stderr, "bad parameter: %s\n", argv[i]); return 2; } }
    if (n < 1 || n > 500) { fprintf(stderr, "N out of range\n"); return 2; }
    return generate(P, n, (unsigned long long)seed * 1000003ULL + (unsigned long long)n * 131 + fam, stdout);
}
