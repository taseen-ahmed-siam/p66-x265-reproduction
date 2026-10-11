from pathlib import Path

text = Path("source/encoder/search.cpp").read_text()


def extract_function(signature):
    start = text.index(signature)
    brace = text.index("{", start)

    depth = 0
    for i in range(brace, len(text)):
        if text[i] == "{":
            depth += 1
        elif text[i] == "}":
            depth -= 1
            if depth == 0:
                return text[start:i + 1]

    raise RuntimeError("function end not found")


qt = extract_function("Search::codeIntraLumaQT(")
pred = extract_function("Search::estIntraPredQT(")

qt_required = [
    "p66::EmbedState p66TUEntryState = mode.p66State;",
    "p66::EmbedState p66FullState = p66TUEntryState;",
    "p66::tryEmbedPayloadN3HighFrequency4x4(",
    "cu.m_partSize[0] == SIZE_NxN",
    "cuGeom.log2CUSize == 3",
    "log2TrSize == 2",
    "p66FullState = mode.p66State;",
    "/* P66: split candidate starts from TU entry state */",
    "/* P66: full TU won, restore its carrier state */",
]

pred_required = [
    "p66::EmbedState p66PUEntryState = intraMode.p66State;",
    "/* P66: rejected intra candidates must not consume state */",
    "/* P66: re-run winner from clean PU entry state */",
]

missing = [x for x in qt_required if x not in qt]
missing += [x for x in pred_required if x not in pred]

assert not missing, "Missing P66 intra wiring:\n" + "\n".join(missing)

assert pred.count("intraMode.p66State = p66PUEntryState;") >= 2

print("[PASS] P66 intra DST + candidate state wiring")
