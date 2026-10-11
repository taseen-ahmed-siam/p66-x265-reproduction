from pathlib import Path

text = Path("source/common/param.cpp").read_text()

def extract_function(signature):
    start = text.index(signature)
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
    return text[start:end]

main_parser = extract_function("int x265_param_parse(")

needle = 'OPT("p66-payload") p->p66PayloadFile = strdup(value);'

assert needle in main_parser, (
    "P66 payload option is missing from x265_param_parse()"
)

assert text.count(needle) == 1, (
    "P66 payload parser entry must exist exactly once"
)

print("[PASS] P66 payload option is registered in main x265_param_parse")
