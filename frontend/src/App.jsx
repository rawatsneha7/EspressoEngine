import { useState, useEffect } from 'react'
import reactLogo from './assets/react.svg'
import viteLogo from './assets/vite.svg'
import heroImg from './assets/hero.png'
import './App.css'
import { auth, googleProvider } from './firebase.js';
import { signInWithPopup } from 'firebase/auth';

function App() {
const [userData, setUserData] = useState(null);
  const [loading, setLoading] = useState(true);

  useEffect(() => {
    fetch('https://api.github.com/users/sneharawat')
      .then(res => res.json())
      .then(data => {
        setUserData(data);
        setLoading(false);
      });
  }, []);

  return (
    <>
      <section id="center">
       <div className="hero gradient-card gradient-glow">
          <img src="https://cdn-icons-png.flaticon.com/512/924/924514.png" width="170" height="179" alt="Espresso Logo" className="main-logo" />
        </div>
        <div>
         <h1 className="gradient-text">
           EspressoEngine
         </h1>
          <p className="gradient-text">
            <i><b>Monitoring GitHub activity for the team.</b></i>
          </p>
        </div>
        <div className="stats-container" style={{ display: 'flex', gap: '20px', justifyContent: 'center' }}>
    <div className="stat-card">
      <h3><i>Public Repos</i></h3>
      <p>{loading ? <span className="pulse">...</span> : userData?.public_repos}</p>
  </div>
  <div className="stat-card">
    <h3><i>Total Commits</i></h3>
   <p>{loading ? <span className="pulse">...</span> : userData?.public_repos}</p>
  </div>
  <div className="stat-card">
    <h3><i>Active Issues</i></h3>
  <p>{loading ? <span className="pulse">...</span> : userData?.public_repos}</p>
  </div>
</div>
    {/* ADD STARTING HERE */}
          <section className="projects-grid">
            <div className="project-card">
              <div className="project-image ecom-bg"></div>
              <div className="project-info">
                <h4>🚀 Git Activity Tracking</h4>
                <p>Visualize commit history, productivity streaks, and repository engagement.</p>
                <div className="tag">React</div>
              </div>
            </div>

            <div className="project-card">
              <div className="project-image resume-bg"></div>
              <div className="project-info">
                <h4>⏳ Coding Time Tracker</h4>
                <p>Analyze coding time, active hours, and productivity patterns in real time.</p>
                <div className="tag">Python</div>
              </div>
            </div>
          </section>
          <section className="sci-fi-nexus">
            <div className="scan-line"></div> {/* Interactive Sci-Fi element */}

            <div className="projects-grid">
              <div className="project-card sci-fi-border">
                <div className="project-image language-bg">
                  <div className="glitch-overlay"></div>
                </div>
                <div className="project-info">
                  <div className="status-dot"></div>
                  <h4>💻 Language Usage Analyzer</h4>
                  <p>Monitor language activity, framework usage, and developer skill analytics.</p>
                  <div className="tag">REACT_OS</div>
                </div>
              </div>

              <div className="project-card sci-fi-border">
                <div className="project-image repository-bg">
                  <div className="glitch-overlay"></div>
                </div>
                <div className="project-info">
                  <div className="status-dot"></div>
                  <h4>📂 Repository Statistics</h4>
                  <p>Analyze repository growth, developer activity, and GitHub project statistics.</p>
                  <div className="tag">PYTHON_CORE</div>
                </div>
              </div>
            </div>
          </section>
          {/* ADD ENDING HERE */}
      </section>

      <div className="ticks"></div>

      <section id="next-steps">
        <div id="docs">
          <svg className="icon" role="presentation" aria-hidden="true">

          </svg>


          <svg className="icon" role="presentation" aria-hidden="true">
            <use href="/icons.svg#social-icon"></use>
          </svg>
          <h2>Connect with us</h2>
          <p>Join the Vite community</p>
          <ul>
            <li>
              <a href="https://github.com/vitejs/vite" target="_blank">
                <svg
                  className="button-icon"
                  role="presentation"
                  aria-hidden="true"
                >
                  <use href="/icons.svg#github-icon"></use>
                </svg>
                GitHub
              </a>
            </li>
            <li>
              <a href="https://chat.vite.dev/" target="_blank">
                <svg
                  className="button-icon"
                  role="presentation"
                  aria-hidden="true"
                >
                  <use href="/icons.svg#discord-icon"></use>
                </svg>
                Discord
              </a>
            </li>
            <li>
              <a href="https://x.com/vite_js" target="_blank">
                <svg
                  className="button-icon"
                  role="presentation"
                  aria-hidden="true"
                >
                  <use href="/icons.svg#x-icon"></use>
                </svg>
                X.com
              </a>
            </li>
            <li>
              <a href="https://bsky.app/profile/vite.dev" target="_blank">
                <svg
                  className="button-icon"
                  role="presentation"
                  aria-hidden="true"
                >
                  <use href="/icons.svg#bluesky-icon"></use>
                </svg>
                Bluesky
              </a>
            </li>
          </ul>
        </div>
      </section>

      <div className="ticks"></div>
      <section id="spacer"></section>
    </>
  )
}
<header className="header-flex">
  <div className="logo-box">
    <img src={heroImg} className="main-logo" alt="Logo" />
  </div>
  <div className="text-box">
    <h1 className="espresso-title">EspressoEngine</h1>
    <p className="espresso-subtitle">Monitoring GitHub activity for the team.</p>
  </div>
</header>
export default App
