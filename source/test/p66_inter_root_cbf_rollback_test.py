from pathlib import Path

text = Path("source/encoder/search.cpp").read_text()

start = text.index("Search::encodeResAndCalcRdInterCU")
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

fn = text[start:end]

required = [
    "p66::EmbedState p66ResidualEntryState = interMode.p66State;",
    "/* P66: root CBF zero removes the entire residual tree */",
    "interMode.p66State = p66ResidualEntryState;",
]

missing = [x for x in required if x not in fn]

assert not missing, (
    "Missing root-CBF P66 rollback:\n" +
    "\n".join(missing)
)

print("[PASS] P66 inter root-CBF-zero state rollback")
