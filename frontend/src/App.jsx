import { useCallback, useEffect, useState } from 'react'
import './App.css'
import { fetchDashboard, reportUrl } from './api.js'
import StatCards from './components/StatCards.jsx'
import ScoreCard from './components/ScoreCard.jsx'
import LanguageChart from './components/LanguageChart.jsx'
import Insights from './components/Insights.jsx'
import RepoTable from './components/RepoTable.jsx'

const DEFAULT_USER = new URLSearchParams(window.location.search).get('user') || 'rawatsneha7'

export default function App() {
  const [input, setInput] = useState(DEFAULT_USER)
  const [data, setData] = useState(null)
  const [error, setError] = useState('')
  const [loading, setLoading] = useState(false)

  const load = useCallback(async (username) => {
    const name = username.trim()
    if (!name) return
    setLoading(true)
    setError('')
    try {
      setData(await fetchDashboard(name))
      const url = new URL(window.location.href)
      url.searchParams.set('user', name)
      window.history.replaceState(null, '', url)
    } catch (e) {
      setData(null)
      setError(e.message === 'Failed to fetch' ? 'Cannot reach the EspressoEngine backend on port 18080.' : e.message)
    } finally {
      setLoading(false)
    }
  }, [])

  // Load the default profile once on startup.
  useEffect(() => {
    const timer = setTimeout(() => load(DEFAULT_USER), 0)
    return () => clearTimeout(timer)
  }, [load])

  return (
    <div className="app">
      <header className="header">
        <div className="brand">
          <span className="logo" aria-hidden="true">☕</span>
          <div>
            <h1>EspressoEngine</h1>
            <p className="muted">Developer productivity intelligence for any GitHub profile</p>
          </div>
        </div>
        <form
          className="search"
          onSubmit={(e) => {
            e.preventDefault()
            load(input)
          }}
        >
          <input
            value={input}
            onChange={(e) => setInput(e.target.value)}
            placeholder="GitHub username"
            aria-label="GitHub username"
          />
          <button className="button" type="submit" disabled={loading}>
            {loading ? 'Brewing…' : 'Analyze'}
          </button>
        </form>
      </header>

      {error && <div className="card error">{error}</div>}

      {loading && !data && <div className="card muted">Fetching repositories…</div>}

      {data && (
        <main className={loading ? 'dim' : ''}>
          <h2 className="profile-title">
            <a href={`https://github.com/${data.username}`} target="_blank" rel="noreferrer">
              @{data.username}
            </a>
          </h2>
          <StatCards analytics={data.analytics} />
          <div className="grid-2">
            <ScoreCard breakdown={data.analytics.scoreBreakdown} />
            <LanguageChart languages={data.languages} />
          </div>
          <Insights insights={data.insights} topRepository={data.topRepository} />
          <RepoTable repos={data.repos} reportHref={reportUrl(data.username)} />
        </main>
      )}

      <footer className="footer muted">C++ · Crow · libcurl · React</footer>
    </div>
  )
}
