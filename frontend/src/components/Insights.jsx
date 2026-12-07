const ICONS = { positive: '▲', neutral: '●', suggestion: '◆' }

export default function Insights({ insights, topRepository }) {
  return (
    <section className="card">
      <h2>Insights</h2>
      {topRepository?.url && (
        <p className="top-repo">
          Flagship project:{' '}
          <a href={topRepository.url} target="_blank" rel="noreferrer">
            {topRepository.name}
          </a>{' '}
          <span className="muted">
            ★ {topRepository.stars} · {topRepository.language}
          </span>
        </p>
      )}
      <ul className="insights">
        {insights.map((i, idx) => (
          <li key={idx} className={`insight ${i.level}`}>
            <span className="insight-icon" aria-hidden="true">
              {ICONS[i.level] || '●'}
            </span>
            <span>{i.message}</span>
          </li>
        ))}
      </ul>
    </section>
  )
}
