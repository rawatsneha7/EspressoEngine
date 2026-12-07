const COMPONENTS = [
  { key: 'activity', label: 'Activity', weight: 30 },
  { key: 'popularity', label: 'Popularity', weight: 25 },
  { key: 'community', label: 'Community', weight: 15 },
  { key: 'diversity', label: 'Diversity', weight: 15 },
  { key: 'originality', label: 'Originality', weight: 15 },
]

export default function ScoreCard({ breakdown }) {
  const score = breakdown.score
  const angle = (score / 100) * 360

  return (
    <section className="card score-card">
      <h2>Productivity score</h2>
      <div className="score-body">
        <div
          className="score-ring"
          style={{ background: `conic-gradient(var(--latte) ${angle}deg, var(--track) 0deg)` }}
          role="img"
          aria-label={`Productivity score ${score} out of 100`}
        >
          <div className="score-inner">
            <span className="score-number">{Math.round(score)}</span>
            <span className="score-max">/ 100</span>
          </div>
        </div>
        <ul className="bars">
          {COMPONENTS.map((c) => (
            <li key={c.key}>
              <div className="bar-label">
                <span>{c.label}</span>
                <span className="muted">{Math.round(breakdown[c.key] * 100)}% · weight {c.weight}%</span>
              </div>
              <div className="bar-track">
                <div className="bar-fill" style={{ width: `${breakdown[c.key] * 100}%` }} />
              </div>
            </li>
          ))}
        </ul>
      </div>
    </section>
  )
}
