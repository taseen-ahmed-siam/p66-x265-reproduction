from pathlib import Path

text = Path("source/encoder/search.cpp").read_text()

start = text.index("Search::estimateResidualQT")
brace = text.index("{", start)

depth = 0
end = None
for i in range(brace, len(text)):
    if text[i] == "{":
        depth += 1
    elif text[i] == "}":
        depth -= 1
        if depth == 0:
            end = i + 1
            break

assert end is not None
fn = text[start:end]

marker = "if (splitCost.rdcost < fullCost.rdcost)"
pos = fn.index(marker)

if_brace = fn.index("{", pos)

depth = 0
if_end = None
for i in range(if_brace, len(fn)):
    if fn[i] == "{":
        depth += 1
    elif fn[i] == "}":
        depth -= 1
        if depth == 0:
            if_end = i + 1
            break

assert if_end is not None

rest = fn[if_end:]
rest_lstrip = rest.lstrip()

assert rest_lstrip.startswith("else"), (
    "split winner if-block must be followed directly by else"
)

else_pos = if_end + (len(rest) - len(rest_lstrip))
else_brace = fn.index("{", else_pos)

depth = 0
else_end = None
for i in range(else_brace, len(fn)):
    if fn[i] == "{":
        depth += 1
    elif fn[i] == "}":
        depth -= 1
        if depth == 0:
            else_end = i + 1
            break

assert else_end is not None

else_block = fn[else_brace:else_end]

assert "/* P66: split TU rejected, rollback child carrier state */" in else_block
assert "mode.p66State = p66TUEntryState;" in else_block

print("[PASS] P66 split rollback is inside full-TU winner branch")
