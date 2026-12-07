const fmt = new Intl.NumberFormat('en', { notation: 'compact', maximumFractionDigits: 1 })

export default function StatCards({ analytics }) {
  const stats = [
    { label: 'Repositories', value: analytics.totalRepos, hint: `${analytics.originalRepos} original` },
    { label: 'Stars', value: analytics.totalStars, hint: `${analytics.starsPerRepo} per repo` },
    { label: 'Forks', value: analytics.totalForks, hint: `${analytics.openIssues} open issues` },
    { label: 'Active (90 days)', value: analytics.activeRepos, hint: `Top language: ${analytics.topLanguage}` },
  ]

  return (
    <section className="stat-grid">
      {stats.map((s) => (
        <div className="card stat" key={s.label}>
          <span className="stat-label">{s.label}</span>
          <span className="stat-value">{fmt.format(s.value)}</span>
          <span className="stat-hint">{s.hint}</span>
        </div>
      ))}
    </section>
  )
}
