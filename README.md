# ☕ EspressoEngine

[![CI](https://github.com/rawatsneha7/EspressoEngine/actions/workflows/ci.yml/badge.svg)](https://github.com/rawatsneha7/EspressoEngine/actions/workflows/ci.yml)
![C++17](https://img.shields.io/badge/C%2B%2B-17-blue) ![Crow](https://img.shields.io/badge/Crow-REST-orange) ![React](https://img.shields.io/badge/React-19-61dafb) ![Vite](https://img.shields.io/badge/Vite-8-646cff)

**Developer Productivity Intelligence Platform.** Enter any GitHub username and EspressoEngine pulls the account's public repositories, scores the developer's productivity from 0 to 100, breaks down their languages, and writes plain-English insights about the profile.

It has two parts. A **C++17 REST API** (Crow + libcurl) does the data collection and analysis. A **React dashboard** displays the results.

### 🌐 Live demo: **[espressoengine.vercel.app](https://espressoengine.vercel.app)**

Try it with any username, e.g. [espressoengine.vercel.app/?user=octocat](https://espressoengine.vercel.app/?user=octocat). The backend runs on a free plan that sleeps when idle, so the first request after a quiet period can take about 50 seconds. See [Deployment](#deployment) for how it is hosted.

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
├── Dockerfile                  # Container image for the backend (used by Render)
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

## Deployment

The live site is split across two free hosts, one per part of the app.

```
Browser ──▶ Vercel (React dashboard, static files)
               │  VITE_API_URL
               ▼
            Render (C++ Crow server in Docker) ──▶ GitHub REST API
```

| Part | Host | URL |
|---|---|---|
| Dashboard | Vercel (Hobby, free) | https://espressoengine.vercel.app |
| REST API | Render web service (free, Singapore) | https://espressoengine-api.onrender.com/api/health |

### Why this setup

- **The backend is a long-running C++ server**, not serverless functions, so it needs a host that runs a container all the time. Render runs any Dockerfile on its free plan.
- **The dashboard is just static files** after `npm run build`, which Vercel serves from a global CDN and rebuilds automatically on every push.
- **Splitting them keeps each part simple:** no code changes were needed. The server already reads `PORT` from the environment and sends `Access-Control-Allow-Origin: *`, and the dashboard already reads `VITE_API_URL`.
- **A GitHub token is required in production.** Free hosts share outgoing IP addresses, and GitHub's unauthenticated limit (60 requests/hour) is counted per IP, so it is used up by other tenants. A token raises the limit to 5,000 requests/hour for this app alone.

### How it was deployed

1. **Dockerfile.** A two-stage [`Dockerfile`](Dockerfile): an Ubuntu 24.04 build stage installs the compiler, CMake, libcurl, OpenSSL, nlohmann/json and Asio and builds the server (tests off); a slim runtime stage holds only the binary plus `libcurl4t64`, `libssl3t64` and CA certificates. It listens on port `10000`.
2. **Backend on Render.** New → Web Service → *Public Git Repository* (`https://github.com/rawatsneha7/EspressoEngine`), branch `main`, runtime Docker (auto-detected), region Singapore, instance type Free.
3. **GitHub token.** A classic personal access token with **no scopes** (read-only public data), added in Render → Environment as `GITHUB_TOKEN`, then *Save, rebuild, and deploy*.
4. **Dashboard on Vercel.** Add New Project → import this repo, root directory `frontend`, preset Vite, environment variable `VITE_API_URL=https://espressoengine-api.onrender.com`, Deploy.

### Updating the live site

- **Frontend:** pushing to `main` redeploys Vercel automatically.
- **Backend:** Render was connected as a public repo, so it does not auto-deploy. After changing C++ code, open the service on Render and click **Manual Deploy → Deploy latest commit**.
- **Token:** if the token is revoked or expires, lookups fail with `429 rate limit`. Create a new no-scope token and replace `GITHUB_TOKEN` on Render.

## Tech stack

**Backend:** C++17 · Crow · libcurl · nlohmann/json · CMake · GitHub REST API
**Frontend:** React 19 · Vite
**CI:** GitHub Actions (build, unit tests, lint)

## Roadmap

- [ ] Commit-level analytics (commit frequency, contribution streaks)
- [ ] Persistent cache (SQLite or Redis)
- [ ] Compare two developers side by side
- [x] Docker image and live deployment (Render + Vercel)
- [ ] One-click deploy button
