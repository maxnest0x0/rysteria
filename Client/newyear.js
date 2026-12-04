const tree = document.createElement('div');
tree.innerHTML = '🎄';
tree.style.cssText = 'position: fixed; top: 50%; left: 50%; transform: translate(-50%, -50%); z-index: 1; font-size: 350px; opacity: 0.7; pointer-events: none; filter: drop-shadow(0 0 30px rgba(0,255,100,0.6));';
document.body.appendChild(tree);
