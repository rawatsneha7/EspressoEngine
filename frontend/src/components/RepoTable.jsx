import { useMemo, useState } from 'react'

const COLUMNS = [
  { key: 'name', label: 'Repository' },
  { key: 'language', label: 'Language' },
  { key: 'stars', label: 'Stars' },
  { key: 'forks', label: 'Forks' },
  { key: 'issues', label: 'Issues' },
  { key: 'pushedAt', label: 'Last push' },
]

export default function RepoTable({ repos, reportHref }) {
  const [sortKey, setSortKey] = useState('stars')
  const [desc, setDesc] = useState(true)
  const [hideForks, setHideForks] = useState(false)

  const rows = useMemo(() => {
    const list = hideForks ? repos.filter((r) => !r.fork) : repos
    return [...list].sort((a, b) => {
      const x = a[sortKey]
      const y = b[sortKey]
      const cmp = typeof x === 'number' ? x - y : String(x).localeCompare(String(y))
      return desc ? -cmp : cmp
    })
  }, [repos, sortKey, desc, hideForks])

  const sortBy = (key) => {
    if (key === sortKey) setDesc(!desc)
    else {
      setSortKey(key)
      setDesc(true)
    }
  }

  return (
    <section className="card">
      <div className="table-head">
        <h2>Repositories</h2>
        <div className="table-actions">
          <label className="toggle">
            <input type="checkbox" checked={hideForks} onChange={(e) => setHideForks(e.target.checked)} />
            Hide forks
          </label>
          <a className="button secondary" href={reportHref}>
            Download CSV
          </a>
        </div>
      </div>
      <div className="table-wrap">
        <table>
          <thead>
            <tr>
              {COLUMNS.map((c) => (
                <th key={c.key}>
                  <button className="sort" onClick={() => sortBy(c.key)}>
                    {c.label}
                    {sortKey === c.key ? (desc ? ' ↓' : ' ↑') : ''}
                  </button>
                </th>
              ))}
            </tr>
          </thead>
          <tbody>
            {rows.map((r) => (
              <tr key={r.name}>
                <td>
                  <a href={r.url} target="_blank" rel="noreferrer">
                    {r.name}
                  </a>
                  {r.fork && <span className="pill">fork</span>}
                  {r.description && <div className="muted small">{r.description}</div>}
                </td>
                <td>{r.language}</td>
                <td>{r.stars}</td>
                <td>{r.forks}</td>
                <td>{r.issues}</td>
                <td>{r.pushedAt ? r.pushedAt.slice(0, 10) : '—'}</td>
              </tr>
            ))}
          </tbody>
        </table>
      </div>
    </section>
  )
}
