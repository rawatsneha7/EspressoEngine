# ☕ EspressoEngine

[![CI](https://github.com/rawatsneha7/EspressoEngine/actions/workflows/ci.yml/badge.svg)](https://github.com/rawatsneha7/EspressoEngine/actions/workflows/ci.yml)
![C++17](https://img.shields.io/badge/C%2B%2B-17-blue) ![Crow](https://img.shields.io/badge/Crow-REST-orange) ![React](https://img.shields.io/badge/React-19-61dafb) ![Vite](https://img.shields.io/badge/Vite-8-646cff)

**Developer Productivity Intelligence Platform.** Enter any GitHub username and EspressoEngine pulls the account's public repositories, scores the developer's productivity from 0 to 100, breaks down their languages, and writes plain-English insights about the profile.

It has two parts. A **C++17 REST API** (Crow + libcurl) does the data collection and analysis. A **React dashboard** displays the results.

---

## Features

- **GitHub data collection.** Fetches every public repository with full pagination (up to 1,000 repos), optional token authentication, and a 5-minute in-memory cache to save API quota.
- **Productivity score (0–100)** built from five weighted, explainable components:

  | Component | Weight | Measures |
  |---|---|---|
  | Activity | 30% | Share of original repos pushed to in the last 90 days |
  | Popularity | 25% | Total stars, log scale (10k stars = max) |
  | Community | 15% | Total forks, log scale |
  | Diversity | 15% | Distinct languages (5+ = max) |
  | Originality | 15% | Share of repos that are not forks |

- **Language distribution** and **flagship repository** detection.
- **Insights engine.** Rule-based observations about popularity, star concentration, activity, specialisation, community and portfolio make-up.
- **Report export.** Downloadable CSV (RFC 4180 escaping) or plain-text reports.
- **Clear errors.** Unknown users return `404`, rate limits `429`, invalid usernames `400`, all as JSON.
- **Dashboard.** Stat cards, score ring with a component breakdown, language bars, insights, and a sortable repository table with a fork filter and CSV download.

## Architecture

```
React dashboard (Vite)  ──HTTP/JSON──▶  Crow REST server (C++17, :18080)
                                          ├── GitHubService         GitHub REST API via libcurl
                                          │                         (pagination, token auth, caching)
                                          ├── ProductivityAnalyzer  totals, languages, 0-100 score
                                          ├── AIInsights            rule-based insights
                                          └── ReportExporter        CSV / TXT reports
```

## Project structure

```
EspressoEngine/
├── main.cpp                    # Crow server: routes, JSON responses, error handling
├── CMakeLists.txt              # espresso_core library, server, tests
├── src/
│   ├── github/                 # GitHubService: API client
│   ├── analytics/              # ProductivityAnalyzer: metrics and score
│   ├── ai/                     # AIInsights: insight rules
│   ├── export/                 # ReportExporter: CSV / TXT
│   ├── api/                    # JSON mappers for API responses
│   ├── models/                 # Repo model
│   └── crow/                   # Vendored Crow framework (third-party, header-only)
├── tests/
│   └── test_core.cpp           # Unit tests (no network needed)
├── frontend/                   # React + Vite dashboard
│   ├── src/
│   │   ├── App.jsx             # Page layout and data loading
│   │   ├── api.js              # Backend client
│   │   └── components/         # StatCards, ScoreCard, LanguageChart, Insights, RepoTable
│   └── vite.config.js          # Dev proxy /api → localhost:18080
└── .github/workflows/ci.yml    # Builds and tests backend and frontend on every push
```

## REST API

Base URL: `http://localhost:18080`

| Method | Endpoint | Returns |
|---|---|---|
| GET | `/api/health` | `{ "status": "ok" }` |
| GET | `/api/dashboard/<username>` | Everything below in one response |
| GET | `/api/analytics/<username>` | Totals, top language, productivity score and breakdown |
| GET | `/api/repos/<username>` | Repositories: language, stars, forks, issues, fork flag, last push, URL |
| GET | `/api/languages/<username>` | `{ "<language>": repoCount }` |
| GET | `/api/insights/<username>` | `[{ "category", "level", "message" }]` |
| GET | `/api/report/<username>?format=csv\|txt` | Downloadable report |

Example (`/api/analytics/<username>`):

```json
{
  "username": "octocat",
  "totalRepos": 8,
  "originalRepos": 7,
  "activeRepos": 2,
  "totalStars": 19870,
  "totalForks": 21540,
  "openIssues": 310,
  "topLanguage": "Ruby",
  "starsPerRepo": 2483.8,
  "productivityScore": 73.4,
  "scoreBreakdown": {
    "score": 73.4, "activity": 0.29, "popularity": 1.0,
    "community": 1.0, "diversity": 0.6, "originality": 0.88
  }
}
```
(Numbers are illustrative.)

## Getting started

### 1. Backend

Requirements: CMake ≥ 3.16, a C++17 compiler, libcurl, OpenSSL, nlohmann/json and Asio.

```bash
# Ubuntu / Debian
sudo apt install build-essential cmake libcurl4-openssl-dev libssl-dev nlohmann-json3-dev libasio-dev
# macOS
brew install cmake curl openssl nlohmann-json asio
# Windows (MSYS2 UCRT64)
pacman -S mingw-w64-ucrt-x86_64-{gcc,cmake,curl,nlohmann-json,asio}

cmake -S . -B build
cmake --build build
ctest --test-dir build          # unit tests

export GITHUB_TOKEN=<token>     # optional: raises the GitHub limit from 60 to 5,000 requests/hour
./build/EspressoEngine          # http://localhost:18080
```

| Variable | Default | Purpose |
|---|---|---|
| `PORT` | `18080` | Server port |
| `GITHUB_TOKEN` | none | GitHub personal access token (no scopes needed) |
| `GITHUB_API_URL` | `https://api.github.com` | API base URL (point it at a mock for tests) |

### 2. Dashboard

```bash
cd frontend
npm install
npm run dev                     # http://localhost:5173 (proxies /api to the backend)
```

Open `http://localhost:5173/?user=<github-username>`. To point a production build at a deployed backend, set `VITE_API_URL` (see `frontend/.env.example`).

## Tech stack

**Backend:** C++17 · Crow · libcurl · nlohmann/json · CMake · GitHub REST API
**Frontend:** React 19 · Vite
**CI:** GitHub Actions (build, unit tests, lint)

## Roadmap

- [ ] Commit-level analytics (commit frequency, contribution streaks)
- [ ] Persistent cache (SQLite or Redis)
- [ ] Compare two developers side by side
- [ ] Docker image and one-click deployment

## Contributors

- **Sneha Rawat** ([@rawatsneha7](https://github.com/rawatsneha7))
- **Vedant Tewari** ([@Vedu385](https://github.com/Vedu385))

Originally developed at [Vedu385/EspressoEngine](https://github.com/Vedu385/EspressoEngine). This repository keeps the full commit history.
