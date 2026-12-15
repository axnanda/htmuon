import resource,subprocess,sys,os
for f in sys.argv[2:]:
    r0=resource.getrusage(resource.RUSAGE_CHILDREN)
    out=subprocess.run([sys.argv[1]],stdin=open(f),capture_output=True).stdout
    r1=resource.getrusage(resource.RUSAGE_CHILDREN)
    open('/tmp/claude-0/s/018152782287/scratchpad/g4/o.out','wb').write(out)
    sc=subprocess.run(['./scorer',f,'/tmp/claude-0/s/018152782287/scratchpad/g4/o.out'],capture_output=True,text=True).stdout.split('\n')
    print(os.path.basename(f),"cpu %.3f"%(r1.ru_utime-r0.ru_utime+r1.ru_stime-r0.ru_stime),"maxrss_MB %.1f"%(r1.ru_maxrss/1024),sc[0],sc[-2])
