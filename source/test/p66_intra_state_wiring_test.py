from pathlib import Path

text = Path("source/encoder/analysis.cpp").read_text()

start = text.index("uint64_t Analysis::compressIntraCU")
end = text.index("void Analysis::PMODE::processTasks", start)
fn = text[start:end]

required = [
    "p66::EmbedState p66EntryState = m_p66State;",
    "md.pred[PRED_INTRA].p66State = p66EntryState;",
    "md.pred[PRED_INTRA_NxN].p66State = p66EntryState;",
    "mode.p66State = p66EntryState;",
    "m_p66State = p66EntryState;",
    "splitPred->p66State = m_p66State;",
    "p66CommitState(*md.bestMode);",
]

missing = [x for x in required if x not in fn]

assert not missing, "Missing P66 intra state wiring:\n" + "\n".join(missing)

print("[PASS] P66 intra candidate state wiring")
