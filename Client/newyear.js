const oldTree = document.getElementById('ny-tree-container');
if (oldTree) oldTree.remove();

const style = document.createElement('style');
style.textContent = `
  @keyframes treeGlow {
    0%, 100% { filter: drop-shadow(0 0 20px rgba(46, 204, 113, 0.4)); }
    50% { filter: drop-shadow(0 0 35px rgba(46, 204, 113, 0.8)); }
  }
  @keyframes starPulse {
    0%, 100% { transform: scale(1); filter: drop-shadow(0 0 10px #f1c40f); }
    50% { transform: scale(1.15); filter: drop-shadow(0 0 22px #f39c12); }
  }
  @keyframes blinkRed { 0%, 100% { opacity: 1; } 50% { opacity: 0.3; } }
  @keyframes blinkBlue { 0%, 100% { opacity: 0.3; } 50% { opacity: 1; } }
  @keyframes blinkGold { 0%, 100% { opacity: 0.9; } 50% { opacity: 0.2; } }

  #ny-tree-container {
    position: fixed;
    top: 50%;
    left: 50%;
    transform: translate(-50%, -50%);
    z-index: 1;
    pointer-events: none;
    opacity: 0.85;
    animation: treeGlow 4s infinite ease-in-out;
  }
  .ny-star {
    transform-origin: 150px 35px;
    animation: starPulse 2s infinite ease-in-out;
  }
  .light-r { animation: blinkRed 1.5s infinite; }
  .light-b { animation: blinkBlue 1.8s infinite; }
  .light-g { animation: blinkGold 1.2s infinite; }
`;
document.head.appendChild(style);

const container = document.createElement('div');
container.id = 'ny-tree-container';
container.innerHTML = `
  <svg width="380" height="460" viewBox="0 0 300 380" xmlns="http://www.w3.org/2000/svg">
    <defs>
      <linearGradient id="treeGrad1" x1="0" y1="0" x2="0" y2="1">
        <stop offset="0%" stop-color="#2ecc71"/>
        <stop offset="100%" stop-color="#1e8449"/>
      </linearGradient>
      <linearGradient id="treeGrad2" x1="0" y1="0" x2="0" y2="1">
        <stop offset="0%" stop-color="#27ae60"/>
        <stop offset="100%" stop-color="#145a32"/>
      </linearGradient>
    </defs>

    <!-- Ствол -->
    <rect x="132" y="310" width="36" height="45" rx="4" fill="#5d4037" stroke="#3e2723" stroke-width="3"/>

    <!-- Нижний ярус -->
    <polygon points="150,150 40,315 260,315" fill="url(#treeGrad2)" stroke="#145a32" stroke-width="4" stroke-linejoin="round"/>
    <!-- Средний ярус -->
    <polygon points="150,95 60,235 240,235" fill="url(#treeGrad1)" stroke="#145a32" stroke-width="4" stroke-linejoin="round"/>
    <!-- Верхний ярус -->
    <polygon points="150,45 85,155 215,155" fill="url(#treeGrad1)" stroke="#145a32" stroke-width="4" stroke-linejoin="round"/>

    <!-- Гирлянды (линии) -->
    <path d="M 105,135 Q 150,160 195,135" fill="none" stroke="#f1c40f" stroke-width="3" stroke-dasharray="6,4" opacity="0.8"/>
    <path d="M 80,210 Q 150,245 220,210" fill="none" stroke="#f1c40f" stroke-width="3" stroke-dasharray="6,4" opacity="0.8"/>
    <path d="M 60,285 Q 150,325 240,285" fill="none" stroke="#f1c40f" stroke-width="3" stroke-dasharray="6,4" opacity="0.8"/>

    <!-- Ёлочные шары и огоньки -->
    <circle cx="150" cy="95" r="6" fill="#e74c3c" class="light-r"/>
    <circle cx="120" cy="130" r="7" fill="#3498db" class="light-b"/>
    <circle cx="180" cy="130" r="7" fill="#f1c40f" class="light-g"/>
    
    <circle cx="105" cy="185" r="8" fill="#e74c3c" class="light-r"/>
    <circle cx="150" cy="175" r="8" fill="#f1c40f" class="light-g"/>
    <circle cx="195" cy="185" r="8" fill="#3498db" class="light-b"/>
    <circle cx="130" cy="215" r="7" fill="#9b59b6" class="light-r"/>
    <circle cx="170" cy="215" r="7" fill="#e67e22" class="light-b"/>

    <circle cx="85" cy="265" r="9" fill="#3498db" class="light-b"/>
    <circle cx="130" cy="255" r="9" fill="#e74c3c" class="light-r"/>
    <circle cx="175" cy="260" r="9" fill="#f1c40f" class="light-g"/>
    <circle cx="215" cy="270" r="9" fill="#e74c3c" class="light-r"/>
    <circle cx="110" cy="295" r="8" fill="#f1c40f" class="light-g"/>
    <circle cx="155" cy="298" r="8" fill="#3498db" class="light-b"/>
    <circle cx="195" cy="295" r="8" fill="#9b59b6" class="light-r"/>

    <!-- Звезда на макушке -->
    <polygon class="ny-star" points="150,12 158,30 178,32 162,45 167,64 150,53 133,64 138,45 122,32 142,30" fill="#f1c40f" stroke="#d35400" stroke-width="2" stroke-linejoin="round"/>
  </svg>
`;
document.body.appendChild(container);
