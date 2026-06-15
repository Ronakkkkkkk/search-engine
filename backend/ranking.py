import math

def compute_scores(query_words, inverted_index, total_docs):
    scores = {}

    for word in query_words:

        if word not in inverted_index:
            continue

        docs = inverted_index[word]

        df = len(docs)

        if df == 0:
            continue

        idf = math.log(total_docs / df)

        for doc, tf in docs.items():

            score = tf * idf

            if doc not in scores:
                scores[doc] = 0

            scores[doc] += score

    return sorted(
        scores.items(),
        key=lambda x: x[1],
        reverse=True
    )