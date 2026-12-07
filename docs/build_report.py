#!/usr/bin/env python3
"""Chuyển docs/REPORT.md (tập con Markdown) sang HTML để in PDF bằng Chrome.
Không cần thư viện ngoài. Hỗ trợ: heading, đoạn văn, bảng, code fence,
danh sách, đường kẻ ngang, in đậm, code inline, link.
"""
import html
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent
SRC = ROOT / "REPORT.md"
OUT = ROOT / "REPORT.html"


def slug(text: str) -> str:
    t = text.strip().lower()
    t = re.sub(r"[^\w\s-]", "", t, flags=re.UNICODE)
    t = re.sub(r"\s+", "-", t)
    return t.strip("-")


def inline(text: str) -> str:
    codes = []

    def keep_code(m):
        codes.append("<code>" + html.escape(m.group(1), quote=False) + "</code>")
        return f"\x00{len(codes)-1}\x00"

    text = re.sub(r"`([^`]+)`", keep_code, text)
    text = html.escape(text, quote=False)

    text = re.sub(r"\[([^\]]+)\]\(([^)]+)\)", r'<a href="\2">\1</a>', text)
    text = re.sub(r"&lt;(https?://[^&]+)&gt;", r'<a href="\1">\1</a>', text)
    text = re.sub(r"\*\*([^*]+)\*\*", r"<strong>\1</strong>", text)
    text = re.sub(r"(?<!\*)\*([^*]+)\*(?!\*)", r"<em>\1</em>", text)

    for i, c in enumerate(codes):
        text = text.replace(f"\x00{i}\x00", c)
    return text


def split_row(line: str):
    line = line.strip()
    if line.startswith("|"):
        line = line[1:]
    if line.endswith("|"):
        line = line[:-1]
    return [c.strip() for c in line.split("|")]


def is_sep(line: str) -> bool:
    cells = split_row(line)
    return bool(cells) and all(re.fullmatch(r":?-{2,}:?", c) for c in cells if c != "")


def convert(md: str) -> str:
    lines = md.splitlines()
    out = []
    i = 0
    in_list = None  # "ul" | "ol"

    def close_list():
        nonlocal in_list
        if in_list:
            out.append(f"</{in_list}>")
            in_list = None

    while i < len(lines):
        line = lines[i]

        if line.startswith("```"):
            close_list()
            lang = line[3:].strip()
            i += 1
            buf = []
            while i < len(lines) and not lines[i].startswith("```"):
                buf.append(lines[i])
                i += 1
            i += 1
            cls = f' class="language-{html.escape(lang)}"' if lang else ""
            out.append(f"<pre><code{cls}>" + html.escape("\n".join(buf), quote=False) + "</code></pre>")
            continue

        m = re.match(r"^(#{1,6})\s+(.*)$", line)
        if m:
            close_list()
            level = len(m.group(1))
            title = m.group(2).strip()
            out.append(f'<h{level} id="{slug(title)}">{inline(title)}</h{level}>')
            i += 1
            continue

        if re.fullmatch(r"\s*---+\s*", line):
            close_list()
            out.append("<hr>")
            i += 1
            continue

        if line.strip().startswith("|") and i + 1 < len(lines) and is_sep(lines[i + 1]):
            close_list()
            head = split_row(line)
            i += 2
            rows = []
            while i < len(lines) and lines[i].strip().startswith("|"):
                rows.append(split_row(lines[i]))
                i += 1
            out.append("<table><thead><tr>")
            out.extend(f"<th>{inline(c)}</th>" for c in head)
            out.append("</tr></thead><tbody>")
            for r in rows:
                out.append("<tr>")
                out.extend(f"<td>{inline(c)}</td>" for c in r)
                out.append("</tr>")
            out.append("</tbody></table>")
            continue

        m = re.match(r"^\s*[-*]\s+(.*)$", line)
        if m:
            if in_list != "ul":
                close_list()
                out.append("<ul>")
                in_list = "ul"
            out.append(f"<li>{inline(m.group(1))}</li>")
            i += 1
            continue

        m = re.match(r"^\s*\d+\.\s+(.*)$", line)
        if m:
            if in_list != "ol":
                close_list()
                out.append("<ol>")
                in_list = "ol"
            out.append(f"<li>{inline(m.group(1))}</li>")
            i += 1
            continue

        if not line.strip():
            close_list()
            i += 1
            continue

        # đoạn văn: gộp các dòng liên tiếp không đặc biệt
        close_list()
        buf = [line.strip()]
        i += 1
        while i < len(lines):
            nxt = lines[i]
            if (not nxt.strip() or nxt.startswith("```") or nxt.startswith("#")
                    or nxt.strip().startswith("|") or re.match(r"^\s*[-*]\s+", nxt)
                    or re.match(r"^\s*\d+\.\s+", nxt) or re.fullmatch(r"\s*---+\s*", nxt)):
                break
            buf.append(nxt.strip())
            i += 1
        out.append("<p>" + inline(" ".join(buf)) + "</p>")

    close_list()
    return "\n".join(out)


def main():
    md = SRC.read_text(encoding="utf-8")
    body = convert(md)
    css = """
@page { size: A4; margin: 18mm 16mm 18mm 16mm; }
* { box-sizing: border-box; }
body {
  font-family: "DejaVu Serif", "Liberation Serif", Georgia, serif;
  font-size: 10.6pt; line-height: 1.48; color: #1a1a1a;
  margin: 0 auto; max-width: 100%;
}
h1, h2, h3, h4 { font-family: "DejaVu Sans", "Liberation Sans", Arial, sans-serif; color: #123a63; }
h1 { font-size: 23pt; text-align: center; margin: 0 0 8mm; line-height: 1.25; }
h2 { font-size: 15pt; margin: 9mm 0 3mm; padding-bottom: 1.5mm; border-bottom: 2px solid #c9d8ea; page-break-after: avoid; }
h3 { font-size: 12.2pt; margin: 6mm 0 2mm; page-break-after: avoid; }
h4 { font-size: 11pt; margin: 4mm 0 1.5mm; }
p { margin: 0 0 2.6mm; text-align: justify; }
ul, ol { margin: 1.5mm 0 3mm 6mm; padding-left: 4mm; }
li { margin: 0.8mm 0; }
code { font-family: "DejaVu Sans Mono", "Liberation Mono", Consolas, monospace; font-size: 8.9pt;
       background: #f1f4f8; color: #9b1c31; padding: 0.2mm 1.2mm; border-radius: 2px; }
pre { background: #f7f9fc; border: 1px solid #d9e2ee; border-left: 4px solid #4a78b0;
      padding: 2.4mm 3mm; margin: 2.5mm 0 3.5mm; overflow: hidden; page-break-inside: avoid; }
pre code { background: none; color: #17263a; padding: 0; font-size: 8.5pt; line-height: 1.38;
           white-space: pre-wrap; word-break: break-word; }
table { border-collapse: collapse; width: 100%; margin: 2.5mm 0 4mm; font-size: 8.9pt;
        page-break-inside: avoid; }
th, td { border: 1px solid #c8d2df; padding: 1.1mm 1.4mm; vertical-align: top; text-align: left;
         word-break: break-word; }
th { background: #e8eef7; color: #123a63; font-family: "DejaVu Sans", "Liberation Sans", sans-serif; }
tr:nth-child(even) td { background: #fbfcfe; }
a { color: #1c5aa0; text-decoration: none; }
hr { border: none; border-top: 1px solid #cfd8e3; margin: 5mm 0; }
blockquote { margin: 2mm 0; padding: 2mm 4mm; border-left: 4px solid #b9c9dc; background: #f7f9fc; }
/* trang bìa nhẹ: tiêu đề đầu trang */
h1 + p, h1 + table { text-align: center; }
table th:first-child, table td:first-child { }
"""
    doc = f"""<!DOCTYPE html>
<html lang="vi">
<head>
<meta charset="utf-8">
<title>Báo cáo UPL — Nhóm 8</title>
<style>{css}</style>
</head>
<body>
{body}
</body>
</html>
"""
    OUT.write_text(doc, encoding="utf-8")
    print(f"Đã sinh {OUT}")


if __name__ == "__main__":
    main()
