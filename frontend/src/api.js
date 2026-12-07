// Client for the EspressoEngine C++ backend.
// In development Vite proxies /api to http://localhost:18080 (see vite.config.js).
// Set VITE_API_URL to point the built dashboard at a deployed backend.
const API_BASE = (import.meta.env.VITE_API_URL || '').replace(/\/$/, '')

export async function fetchDashboard(username) {
  const res = await fetch(`${API_BASE}/api/dashboard/${encodeURIComponent(username)}`)
  const body = await res.json().catch(() => ({}))
  if (!res.ok) {
    throw new Error(body.error || `Request failed with status ${res.status}`)
  }
  return body
}

export function reportUrl(username, format = 'csv') {
  return `${API_BASE}/api/report/${encodeURIComponent(username)}?format=${format}`
}
