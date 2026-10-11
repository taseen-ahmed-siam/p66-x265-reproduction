from pathlib import Path

search_h = Path("source/encoder/search.h").read_text()
search_cpp = Path("source/encoder/search.cpp").read_text()

required_h = [
    "std::vector<uint8_t> m_p66Payload;",
    "uint64_t m_p66PayloadBitCount;",
]

required_cpp = [
    "m_p66PayloadBitCount = 0;",
    "p66::loadPayloadFile(param.p66PayloadFile, m_p66Payload)",
    "m_p66PayloadBitCount = (uint64_t)m_p66Payload.size() * 8;",
]

missing = []

for item in required_h:
    if item not in search_h:
        missing.append("search.h: " + item)

for item in required_cpp:
    if item not in search_cpp:
        missing.append("search.cpp: " + item)

assert not missing, (
    "Missing P66 Search payload plumbing:\n" +
    "\n".join(missing)
)

print("[PASS] P66 Search payload storage and initialization")
