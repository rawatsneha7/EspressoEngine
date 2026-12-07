# ☕ EspressoEngine

**Developer Productivity Intelligence Platform**: a C++ REST backend that pulls a developer's public GitHub repositories and turns them into analytics, plus a React dashboard to display them.

![C++17](https://img.shields.io/badge/C%2B%2B-17-blue) ![Crow](https://img.shields.io/badge/Crow-REST-orange) ![React](https://img.shields.io/badge/React-19-61dafb) ![Vite](https://img.shields.io/badge/Vite-8-646cff)

---

## Features

| Feature | What it does |
|---|---|
| Repository analytics | Fetches a user's public repos via the GitHub REST API (libcurl) |
| Productivity score | `(2 × stars + forks) / repo count` |
| Language distribution | Number of repositories per primary language |
| Top repository detection | Picks the user's highest-impact repository |
| Dashboard API | One endpoint that returns everything the frontend needs |
| AI insights engine | Rule-based insights (popularity, community engagement, tech diversity) |
| Report export | TXT / CSV report export of repository data |

## Architecture

```
React dashboard (Vite, Firebase Google sign-in)
            │  HTTP / JSON
            ▼
Crow REST server (C++17, port 18080)
   ├── GitHubService         → GitHub REST API via libcurl
   ├── ProductivityAnalyzer  → stars, forks, languages, score, top repo
   ├── AIInsights            → rule-based insights
   └── ReportExporter        → TXT / CSV export
```

## Project structure

```
EspressoEngine/
├── main.cpp                  # Crow app and REST routes
├── CMakeLists.txt
├── src/
│   ├── github/               # GitHubService: API client (libcurl + nlohmann/json)
│   ├── analytics/            # ProductivityAnalyzer
│   ├── ai/                   # AIInsights
│   ├── export/               # ReportExporter
│   ├── models/               # Repo model
│   └── crow/                 # Vendored Crow framework headers (third-party)
└── frontend/                 # React + Vite dashboard
    ├── src/
    │   ├── App.jsx
    │   └── firebase.js       # Firebase auth (config read from .env)
    └── .env.example
```

## REST API

Base URL: `http://localhost:18080`

| Method | Endpoint | Returns |
|---|---|---|
| GET | `/` | Health check |
| GET | `/api/dashboard/<username>` | Analytics + top repository + language breakdown |
| GET | `/api/analytics/<username>` | Totals (repos, stars, forks), top language, productivity score |
| GET | `/api/repos/<username>` | List of repos with language, stars, forks, open issues |
| GET | `/api/languages/<username>` | `{ language: repoCount }` |

Example response from `/api/analytics/torvalds`:

```json
{
  "project": "EspressoEngine",
  "username": "torvalds",
  "totalRepos": 8,
  "totalStars": 210000,
  "totalForks": 62000,
  "topLanguage": "C",
  "productivityScore": 60250.0
}
```
(Numbers are illustrative.)

## Getting started

### Backend (C++)

**Requirements:** CMake ≥ 3.16, a C++17 compiler, libcurl, OpenSSL, nlohmann/json, Asio (needed by Crow).

```bash
# Ubuntu / Debian
sudo apt install build-essential cmake libcurl4-openssl-dev libssl-dev nlohmann-json3-dev libasio-dev

# Windows (MSYS2 UCRT64)
pacman -S mingw-w64-ucrt-x86_64-{gcc,cmake,curl,nlohmann-json,asio}

cmake -S . -B build
cmake --build build
./build/EspressoEngine        # server on http://localhost:18080
```

### Frontend (React)

```bash
cd frontend
cp .env.example .env          # fill in your Firebase web app config
npm install
npm run dev                   # http://localhost:5173
```

## Tech stack

**Backend:** C++17 · Crow · libcurl · nlohmann/json · GitHub REST API
**Frontend:** React 19 · Vite · Firebase Authentication (Google sign-in)

## Roadmap

- [ ] GitHub token support (unauthenticated API is limited to 60 requests/hour)
- [ ] Pagination for users with more than 30 repositories
- [ ] Connect the dashboard to the `/api/dashboard` endpoint
- [ ] Expose AI insights and report export over REST
- [ ] Commit and contribution-streak analytics

## Contributors

- **Sneha Rawat** ([@rawatsneha7](https://github.com/rawatsneha7))
- **Vedant Tewari** ([@Vedu385](https://github.com/Vedu385))

Originally developed at [Vedu385/EspressoEngine](https://github.com/Vedu385/EspressoEngine). This repository keeps the full commit history.
