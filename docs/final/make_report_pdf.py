"""Turn report.md into report.pdf: Times New Roman 12 pt, one-inch margins,
single spacing, left-aligned plain paragraphs.

Needs the reportlab package (python3 -m pip install reportlab) and the Times
New Roman font that ships with macOS. Run from anywhere:
    python3 docs/final/make_report_pdf.py
"""

import re
from pathlib import Path
from xml.sax.saxutils import escape

from reportlab.lib.pagesizes import letter
from reportlab.lib.styles import ParagraphStyle
from reportlab.lib.units import inch
from reportlab.pdfbase import pdfmetrics
from reportlab.pdfbase.ttfonts import TTFont
from reportlab.platypus import Paragraph, SimpleDocTemplate

FONT_FILE = "/System/Library/Fonts/Supplemental/Times New Roman.ttf"
folder = Path(__file__).resolve().parent
source = folder / "report.md"
output = folder / "report.pdf"

pdfmetrics.registerFont(TTFont("TimesNewRoman", FONT_FILE))
style = ParagraphStyle(
    "body", fontName="TimesNewRoman", fontSize=12, leading=13.8, spaceAfter=7, textColor="black"
)


def to_markup(text):
    """Escape the paragraph and make web addresses clickable."""
    text = escape(text)
    return re.sub(r"(https://[^\s,)]+[^\s,).])", r'<link href="\1">\1</link>', text)


paragraphs = [p.strip() for p in source.read_text(encoding="utf-8").split("\n\n") if p.strip()]
document = SimpleDocTemplate(
    str(output), pagesize=letter,
    leftMargin=inch, rightMargin=inch, topMargin=inch, bottomMargin=inch,
    title="File Integrity Checker Final Report", author="Tyler Rex and James Clarke",
    initialFontName="TimesNewRoman", initialFontSize=12,
)
document.build([Paragraph(to_markup(p.replace("\n", " ")), style) for p in paragraphs])
print(f"Wrote {output}")
