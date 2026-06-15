import pickle

with open("index/inverted_index.pkl", "rb") as f:
    idx = pickle.load(f)

print(idx["example"])