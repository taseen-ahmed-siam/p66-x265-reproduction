from pathlib import Path

x265_h = Path("source/x265.h").read_text()
param = Path("source/common/param.cpp").read_text()
cli_h = Path("source/x265cli.h").read_text()
cli_cpp = Path("source/x265cli.cpp").read_text()
encoder = Path("source/encoder/encoder.cpp").read_text()

required = {
    "x265_param field":
        ('const char *p66PayloadFile;', x265_h),

    "default NULL":
        ('param->p66PayloadFile = NULL;', param),

    "parameter parser":
        ('OPT("p66-payload") p->p66PayloadFile = strdup(value);', param),

    "parameter deep copy":
        ('if (src->p66PayloadFile) dst->p66PayloadFile = strdup(src->p66PayloadFile);', param),

    "parameter copy NULL":
        ('else dst->p66PayloadFile = NULL;', param),

    "encoder cleanup":
        ('free((char*)m_param->p66PayloadFile);', encoder),

    "CLI long option":
        ('{ "p66-payload",', cli_h),

    "CLI help":
        ('--p66-payload <filename>', cli_cpp),
}

missing = [
    name for name, (needle, text) in required.items()
    if needle not in text
]

assert not missing, (
    "Missing P66 payload parameter plumbing:\n" +
    "\n".join(missing)
)

print("[PASS] P66 payload parameter plumbing")
