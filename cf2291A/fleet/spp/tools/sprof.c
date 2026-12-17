// sprof.so: LD_PRELOAD sampling profiler. Samples RIP every SPROF_US microseconds of wall time (CLOCK_MONOTONIC
// hrtimer; process must be CPU-bound and pinned). Writes "<hexpc> <count>" lines to $SPROF_OUT at exit.
// PCs are stored relative to the main executable's load base (PIE), so addr2line can use them directly.
#define _GNU_SOURCE
#include <signal.h>
#include <time.h>
#include <ucontext.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <link.h>
#define HS (1 << 20)
static uint64_t keys[HS];
static uint32_t cnts[HS];
static uint64_t base_addr, nsamp, nlost;
static timer_t tid;
static void handler(int sig, siginfo_t *si, void *uc_) {
  (void)sig; (void)si;
  ucontext_t *uc = (ucontext_t *)uc_;
  uint64_t pc = (uint64_t)uc->uc_mcontext.gregs[REG_RIP] - base_addr;
  uint64_t h = (pc * 0x9E3779B97F4A7C15ULL) >> 44;
  for (int t = 0; t < 64; t++) {
    uint64_t i = (h + t) & (HS - 1);
    if (keys[i] == pc + 1) { cnts[i]++; nsamp++; return; }
    if (keys[i] == 0) { keys[i] = pc + 1; cnts[i] = 1; nsamp++; return; }
  }
  nlost++;
}
static int cb(struct dl_phdr_info *info, size_t sz, void *d) { (void)sz; (void)d; if (info->dlpi_name[0] == 0) { base_addr = info->dlpi_addr; return 1; } return 0; }
__attribute__((constructor)) static void sprof_init(void) {
  dl_iterate_phdr(cb, NULL);
  struct sigaction sa; memset(&sa, 0, sizeof sa); sa.sa_sigaction = handler; sa.sa_flags = SA_SIGINFO | SA_RESTART;
  sigaction(SIGPROF, &sa, NULL);
  struct sigevent sev; memset(&sev, 0, sizeof sev); sev.sigev_notify = SIGEV_SIGNAL; sev.sigev_signo = SIGPROF;
  timer_create(CLOCK_MONOTONIC, &sev, &tid);
  long us = getenv("SPROF_US") ? atol(getenv("SPROF_US")) : 50;
  struct itimerspec its; its.it_interval.tv_sec = 0; its.it_interval.tv_nsec = us * 1000; its.it_value = its.it_interval;
  timer_settime(tid, 0, &its, NULL);
}
__attribute__((destructor)) static void sprof_fini(void) {
  struct itimerspec its; memset(&its, 0, sizeof its); timer_settime(tid, 0, &its, NULL);
  const char *o = getenv("SPROF_OUT"); if (!o) o = "sprof.out";
  FILE *f = fopen(o, "w"); if (!f) return;
  fprintf(f, "# samples %llu lost %llu\n", (unsigned long long)nsamp, (unsigned long long)nlost);
  for (uint64_t i = 0; i < HS; i++) if (keys[i]) fprintf(f, "%llx %u\n", (unsigned long long)(keys[i] - 1), cnts[i]);
  fclose(f);
  char mp[4096]; snprintf(mp, sizeof mp, "%s.maps", o);
  FILE *in = fopen("/proc/self/maps", "r"), *outm = fopen(mp, "w");
  if (in && outm) { char buf[1024]; while (fgets(buf, sizeof buf, in)) fputs(buf, outm); }
  if (in) fclose(in); if (outm) fclose(outm);
  FILE *fb = fopen(mp, "a"); if (fb) { fprintf(fb, "#base %llx\n", (unsigned long long)base_addr); fclose(fb); }
}
