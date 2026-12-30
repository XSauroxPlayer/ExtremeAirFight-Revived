"""Print decompiled functions from decomp/EAF/all.c, with the inlined strcpy/strcat/strlen loops folded:
   fn.py ADDRESS ..."""
import pathlib, re, sys
text = (pathlib.Path(__file__).parent.parent / "decomp/EAF/all.c").read_text(errors="replace")
parts = {m[1]: m[0] for m in re.finditer(r"// ===== \S+ @ ([0-9a-f]{8}) =====.*?(?=\n// ===== |\Z)", text, re.S)}
V = r"[\w*()&\[\] .+~-]+?"
RULES = [
    (rf"(\w+) = 0xffffffff;\s*(\w+) = ({V});\s*do {{\s*(\w+) = \2;\s*if \(\1 == 0\) break;\s*\1 = \1 [+-] -?1;\s*\4 = \2 \+ 1;\s*(\w+) = \*\2;\s*\2 = \4;\s*}} while \(\5 != '\\0'\);\s*\1 = ~\1;", r"\1 = strlen0(\3); \4 = end;"),
    (rf"(\w+) = -1;\s*(\w+) = ({V});\s*do {{\s*(\w+) = \2;\s*if \(\1 == 0\) break;\s*\1 = \1 \+ -1;\s*\4 = \2 \+ 1;\s*(\w+) = \*\2;\s*\2 = \4;\s*}} while \(\5 != '\\0'\);", r"\4 = END_OF(\3);"),
    (rf"for \((\w+) = (\w+) >> 2; \1 != 0; \1 = \1 (?:- 1|\+ -1)\) {{.*?}}\s*(?:[^;{{}}]*;\s*)?for \((\w+) = \2 & 3; \3 != 0; \3 = \3 (?:- 1|\+ -1)\) {{.*?}}", r"MEMCPY(\2);"),
]
for a in sys.argv[1:]:
    s = parts.get(a.lower().removeprefix("0x").zfill(8))
    if not s:
        print(f"// {a}: no function starts here\n")
        continue
    for pat, rep in RULES:
        s = re.sub(pat, rep, s, flags=re.S)
    s = "\n".join(l for l in s.splitlines() if l.strip() and not re.match(r"  \w[\w ]*\**\w*( \[\d+\])*;$", l))
    print(s, end="\n\n")
