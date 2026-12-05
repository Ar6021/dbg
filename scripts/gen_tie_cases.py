#!/usr/bin/python
import argparse

DEFAULT_START = 1
DEFAULT_END = 64
DEFAULT_HEADER_PATH = "inc/dbg/pfr_ties.gen.hpp"

ALLOWED_INCLUDE_HEADER_PATH = "inc/dbg/pfr.hpp"

def format_as_header(headername: str, ties: list[str]) -> list[str]:
    src = [
        "#pragma once",
        "#ifndef DBGLOG_INTERNAL_PFR_TIES_NEEDED",
        f"#error \"This header can only be used in {ALLOWED_INCLUDE_HEADER_PATH}\"",
        "#endif // !DBGLOG_INTERNAL_PFR_TIES_NEEDED"
    ]
    src.append(f"#define DBGLOG_INTERNAL_PFR_TIES_COUNT {len(ties)}")
    src.append(f"#define DBGLOG_INTERNAL_PFR_TIES_COUNT_STR \"{len(ties)}\"")
    src.append("#define DBGLOG_INTERNAL_PFR_TIES(t) " + " ".join(ties))
    # 10,00,000 chars in 1 line :)

    return src

def main():
    parser = argparse.ArgumentParser(
        description="Generate tie cases for a given range "
        f"(default: {DEFAULT_START} to {DEFAULT_END})"
    )
    parser.add_argument(
        "--start",
        type=int,
        default=DEFAULT_START,
        help=f"Starting Value for the range (default: {DEFAULT_START})"
    )
    parser.add_argument(
        "--end",
        type=int,
        default=DEFAULT_END,
        help=f"Ending Value for the range, inclusive (default: {DEFAULT_END})"
    )
    parser.add_argument(
        "--to-header",
        type=str,
        nargs="?",
        const=DEFAULT_HEADER_PATH,
        default=None,
        metavar="FILENAME",
        help="Write the output to a header as valid C++ syntax with proper macro"
            f" syntax (default: {DEFAULT_HEADER_PATH})"
    )

    args = parser.parse_args()

    x = int(args.start)
    y = int(args.end)

    if x >= y:
        parser.error("Start must strictly be less than end.")

    lines: list[str] = []
    for i in range(x, y + 1):
        vs = ", ".join(f"v{j}" for j in range(1, i + 1))
        s = f"else if constexpr (N == {i}) {{ auto& [{vs}] = t; return std::tie({vs}); }}"
        lines.append(s)

    if args.to_header is not None:
        header_lines = "\n".join(format_as_header(args.to_header, lines))
        try:
            with open(args.to_header, "w", encoding="utf-8") as f:
                f.write(header_lines)
        except OSError as e:
            print(header_lines)
            parser.error(f"Could not write to '{args.to_header}': {e}")
        print(f"Written to header file: {args.to_header}")
    else:
        print("\n".join(lines))


if __name__ == "__main__":
    main()