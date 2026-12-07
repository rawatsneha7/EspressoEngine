export default function LanguageChart({ languages }) {
  const entries = Object.entries(languages).sort((a, b) => b[1] - a[1])
  const total = entries.reduce((sum, [, n]) => sum + n, 0)
  const max = entries.length ? entries[0][1] : 1

  return (
    <section className="card">
      <h2>Languages</h2>
      {entries.length === 0 ? (
        <p className="muted">No languages detected.</p>
      ) : (
        <ul className="bars">
          {entries.slice(0, 8).map(([lang, count]) => (
            <li key={lang}>
              <div className="bar-label">
                <span>{lang}</span>
                <span className="muted">
                  {count} repo{count === 1 ? '' : 's'} · {Math.round((count / total) * 100)}%
                </span>
              </div>
              <div className="bar-track">
                <div className="bar-fill" style={{ width: `${(count / max) * 100}%` }} />
              </div>
            </li>
          ))}
        </ul>
      )}
    </section>
  )
}
