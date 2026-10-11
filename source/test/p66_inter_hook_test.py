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

required = [
    "p66::EmbedState p66TUEntryState = mode.p66State;",
    "bool p66EmbeddedLuma = false;",
    "p66::tryEmbedPayloadN3HighFrequency4x4(",
    "m_p66PayloadBitCount",
    "p66NumSig",
    "p66::Rng p66AdvancedRng = mode.p66State.rng;",
    "mode.p66State.rng = p66AdvancedRng;",
    "/* P66: split TU rejected, rollback child carrier state */",
]

missing = [x for x in required if x not in fn]

assert not missing, (
    "Missing P66 inter hook wiring:\n" +
    "\n".join(missing)
)

print("[PASS] P66 inter 4x4 transform hook wiring")
