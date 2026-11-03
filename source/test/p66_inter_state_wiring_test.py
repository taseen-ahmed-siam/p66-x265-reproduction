from pathlib import Path

text = Path("source/encoder/analysis.cpp").read_text()

start = text.index("SplitData Analysis::compressInterCU_rd0_4")
end = text.index("SplitData Analysis::compressInterCU_rd5_6", start)
fn = text[start:end]

required = [
    "p66::EmbedState p66EntryState = m_p66State;",
    "md.pred[p66Mode].p66State = p66EntryState;",
    "m_p66State = p66EntryState;",
    "splitPred->p66State = m_p66State;",
    "p66CommitState(*md.bestMode);",
]

missing = [item for item in required if item not in fn]

assert not missing, (
    "Missing P66 inter state wiring:\n" +
    "\n".join(missing)
)

# Split evaluation must capture its sequential child state,
# then restore the parent entry state before non-split candidates.
import re

assert re.search(
    r"splitPred->p66State\s*=\s*m_p66State;\s*"
    r"splitPred->ransdcState\s*=\s*m_ransdcEmbedState;\s*"
    r"m_p66State\s*=\s*p66EntryState;\s*"
    r"m_ransdcEmbedState\s*=\s" + r"ransdcEntryState;",
    fn,
), "Missing P66/RAN-DSC split capture + rollback sequence"

print("[PASS] P66 inter candidate state wiring")
