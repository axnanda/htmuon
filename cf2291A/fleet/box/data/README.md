# pairs.csv: one row per paired concurrent run (TL=4.0 on a 2.3 GHz container unless noted)

- `ab_un1`: screen union{1,2,3}+rev (un UNION=0 vs UNION=1), s1-s4 seeds 1,2
- `ab_UL_2`: screen UL=2
- `ab_UNREV_0`: screen union{1,2,3} no rev
- `ab_UL_5`: screen UL=5
- `ab_unskip`: work-matched value test MAXIT=12M (UNION=0 vs UNION=1 UNSKIP=3)
- `cf_unrev0`: confirm no-rev union, s5-s8 seeds 11-14 (same binary)
- `fin_box_v5`: replication sol_box vs sol_v5, s9-s12 seeds 41-44
- `fin2_box_v5`: replication sol_box vs sol_v5, s13-s16 seeds 51-56
- `fin3_box_v5`: replication sol_box vs sol_v5, s17-s20 seeds 81-84
- `other_box_v5`: safety sol_box vs sol_v5 other 15 tests s1-s2 seeds 61,62
- `sp_box_v5`: sparse p10/p23 sol_box vs sol_v5 s1-s8 seeds 71,72
- `sp_box6_v6`: sparse p10/p23 sol_box6 vs sol_v6 s1-s8 seeds 71,72
