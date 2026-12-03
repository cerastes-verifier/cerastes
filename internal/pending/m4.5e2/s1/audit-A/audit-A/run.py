import subprocess, sys, time, os
from concurrent.futures import ThreadPoolExecutor
D = "build/audit-A"
os.makedirs(D + "/out", exist_ok=True)
jobs = []
for line in open(sys.argv[1]):
    line = line.strip()
    if line:
        f, m = line.split()
        jobs.append((f, m))
def one(job):
    f, m = job
    s = os.path.splitext(os.path.basename(f))[0]
    t0 = time.time()
    with open(f"{D}/out/{s}.{m}.out", "w") as o:
        try:
            rc = subprocess.run(["build/cerastes", "verify", f, "--std=" + m, f"--keep-vpr={D}/out/{s}.{m}.vpr"],
                                stdout=o, stderr=subprocess.STDOUT, timeout=600).returncode
        except subprocess.TimeoutExpired:
            rc = "TIMEOUT"
    return f"{s} {m} rc={rc} t={time.time() - t0:.1f}"
with ThreadPoolExecutor(4) as ex:
    res = list(ex.map(one, jobs))
with open(f"{D}/out/summary-{os.path.basename(sys.argv[1])}", "w") as o:
    o.write("\n".join(res) + "\n")
print("\n".join(res))
