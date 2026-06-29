# Search Engine

A high-performance search engine built from scratch in C++ and Python, designed to demonstrate core Information Retrieval (IR), Systems Programming, and Concurrency concepts.

The project consists of:

- A multi-threaded web crawler (C++)
- An inverted index builder (Python)
- TF-IDF based document ranking
- Modular architecture for future backend and frontend integration

> **Status:** 🚧 In Development

---

## Features

### Web Crawler (C++)

- URL frontier management
- HTTP downloading using libcurl
- HTML link extraction
- Duplicate URL detection
- Breadth-first crawling
- Modular crawler architecture
- Custom ThreadPool implementation (ready for integration)

### Indexing (Python)

- HTML parsing using BeautifulSoup
- Text extraction
- Inverted index construction
- Tokenization
- Multi-word query support

### Ranking

- TF-IDF scoring
- Relevance-based document ranking
- Fast lookup using inverted index

---

## Project Structure

```
search-engine/
│
├── crawler/
│   ├── ThreadPool/
│   ├── URLManager/
│   ├── Downloader/
│   ├── HTMLParser/
│   └── CMakeLists.txt
│
├── indexer/
│   ├── build_index.py
│   ├── search.py
│   └── index/
│
├── backend/          # Planned
├── frontend/         # Planned
│
├── docs/
├── tests/
└── README.md
```

---

## Tech Stack

### C++

- C++17
- STL
- libcurl
- CMake
- MSYS2 / UCRT64

### Python

- BeautifulSoup4
- collections
- math
- json
- regex

---

## Current Architecture

```
Seed URLs
     │
     ▼
URL Manager
     │
     ▼
Downloader (libcurl)
     │
     ▼
HTML Parser
     │
     ▼
Extract Links
     │
     ▼
Save HTML
     │
     ▼
Python Indexer
     │
     ▼
Inverted Index
     │
     ▼
TF-IDF Ranking
     │
     ▼
Search Results
```

---

## Implemented

- [x] CMake project setup
- [x] libcurl integration
- [x] URL manager
- [x] HTML downloader
- [x] Link extraction
- [x] Breadth-first crawler
- [x] ThreadPool implementation
- [x] HTML parsing
- [x] Inverted index
- [x] Multi-word search
- [x] TF-IDF ranking

---

## In Progress

- [ ] Integrate ThreadPool with crawler
- [ ] Parallel crawling
- [ ] Metadata storage

---

## Planned

- [ ] FastAPI backend
- [ ] REST API
- [ ] Frontend UI
- [ ] Incremental indexing
- [ ] Snippet generation
- [ ] Page title extraction
- [ ] Benchmarking
- [ ] Search analytics

---

## Future Improvements

- PageRank
- BM25 Ranking
- Robots.txt support
- Sitemap crawling
- Persistent index storage
- Distributed crawling
- Compression
- Incremental updates
- Phrase search
- Boolean search
- Autocomplete

---

## Learning Goals

This project explores:

- Information Retrieval
- Search Engine Architecture
- Multi-threading
- Thread Pools
- Concurrent Programming
- Networking
- Data Structures
- Systems Programming
- TF-IDF Ranking
- Web Crawling

---

## Roadmap

- [x] Build crawler
- [x] Build indexer
- [x] Implement TF-IDF
- [ ] Parallel crawler
- [ ] Backend APIs
- [ ] Frontend
- [ ] Deploy

---

## License

MIT License
