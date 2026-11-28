import sys

P = "/home/lentera-posko/Documents/lentera_system/lentera-dashboard/server.js"
src = open(P, encoding="utf-8").read()

edits = [
    # 1. A repeated SOS from the same phone refreshes the displayed time (waktu),
    #    not only last_seen, so operators see when the latest update arrived.
    ("          last_seen =\n            excluded.last_seen,\n",
     "          waktu =\n            excluded.waktu,\n"
     "          last_seen =\n            excluded.last_seen,\n"),
    # 2. List most recently active reports first, so an updated report moves to
    #    the top instead of staying at its original position.
    ("            SELECT *\n            FROM reports\n            ORDER BY id DESC\n",
     "            SELECT *\n            FROM reports\n"
     "            ORDER BY COALESCE(last_seen, created_at) DESC, id DESC\n"),
]

for old, new in edits:
    n = src.count(old)
    if n != 1:
        sys.exit(f"PATCH ABORTED: expected 1 match, found {n}: {old[:50]!r}")
    src = src.replace(old, new)

open(P, "w", encoding="utf-8").write(src)
print("PATCH OK")
