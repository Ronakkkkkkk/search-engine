import pickle
from ranking import compute_scores

INDEX_FILE = "index/inverted_index.pkl"

with open(INDEX_FILE, "rb") as f:
    inverted_index = pickle.load(f)

all_docs = set()

for postings in inverted_index.values():
    all_docs.update(postings.keys())

total_docs = len(all_docs)

while True:

    query = input("\nSearch> ").strip().lower()

    if query == "exit":
        break

    words = query.split()

    ranked_results = compute_scores(
        words,
        inverted_index,
        total_docs
    )

    if not ranked_results:
        print("No results found")
        continue

    print("\nResults:")

    for doc, score in ranked_results:
        print(
            f"{doc}  score={score:.4f}"
        )