import os
import pickle
from collections import defaultdict
from bs4 import BeautifulSoup

PAGES_DIR = "../crawler/data/pages"
INDEX_DIR = "index"
INDEX_FILE = os.path.join(INDEX_DIR, "inverted_index.pkl")

inverted_index = defaultdict(dict)

print("Building index...")

for filename in os.listdir(PAGES_DIR):

    if not filename.endswith(".html"):
        continue

    filepath = os.path.join(PAGES_DIR, filename)

    with open(
        filepath,
        "r",
        encoding="utf-8",
        errors="ignore"
    ) as f:
        html = f.read()

    soup = BeautifulSoup(html, "lxml")

    text = soup.get_text(separator=" ")

    words = text.lower().split()

    for word in words:

        word = "".join(
            c for c in word
            if c.isalnum()
        )

        if word:
            if filename not in inverted_index[word]:
                inverted_index[word][filename] = 0

            inverted_index[word][filename] += 1

os.makedirs(INDEX_DIR, exist_ok=True)

with open(INDEX_FILE, "wb") as f:
    pickle.dump(
        dict(inverted_index),
        f
    )

print(
    f"Indexed {len(inverted_index)} unique terms"
)