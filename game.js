const canvas = document.getElementById('gameCanvas');
const ctx = canvas.getContext('2d');

class Mech {
  constructor(x, y, color, isPlayer1) {
    this.x = x;
    this.y = y;
    this.width = 60;
    this.height = 80;
    this.health = 100;
    this.speed = 5;
    this.color = color;
    this.facing = isPlayer1 ? 'right' : 'left';
    this.isAttacking = false;
    this.isDefending = false;
    this.attackCooldown = 0;
    this.attackDamage = 15;
    this.attackRange = 80;
    this.attackDuration = 0;
    this.vy = 0;
    this.isJumping = false;
    this.grounded = true;
    this.isPlayer1 = isPlayer1;
    this.hurtFlash = 0;
  }

  draw() {
    ctx.save();
    
    if (this.hurtFlash > 0) {
      ctx.globalAlpha = 0.5 + Math.sin(Date.now() * 0.05) * 0.5;
    }

    const cx = this.x + this.width / 2;
    const cy = this.y + this.height / 2;

    if (this.facing === 'left') {
      ctx.translate(cx, cy);
      ctx.scale(-1, 1);
      ctx.translate(-cx, -cy);
    }

    const px = 4;

    this.drawPixelMech(this.x, this.y, px);

    if (this.isDefending) {
      ctx.fillStyle = this.isPlayer1 ? 'rgba(0, 170, 255, 0.4)' : 'rgba(255, 68, 68, 0.4)';
      ctx.fillRect(this.x - 10, this.y - 10, this.width + 20, this.height + 20);
    }

    if (this.isAttacking) {
      this.drawAttack();
    }

    ctx.restore();
  }

  drawPixelMech(x, y, px) {
    const colors = this.isPlayer1 
      ? { main: '#00aaff', dark: '#0066aa', light: '#66ddff', accent: '#00ffff' }
      : { main: '#ff4444', dark: '#aa2222', light: '#ff8888', accent: '#ffaa00' };

    ctx.fillStyle = colors.main;
    ctx.fillRect(x + 8*px, y + 3*px, 10*px, 12*px);

    ctx.fillStyle = colors.dark;
    ctx.fillRect(x + 9*px, y + 3*px, 8*px, 4*px);

    ctx.fillStyle = colors.light;
    ctx.fillRect(x + 9*px, y + 4*px, 2*px, 2*px);

    ctx.fillStyle = colors.accent;
    ctx.fillRect(x + 12*px, y + 5*px, 4*px, 2*px);

    ctx.fillStyle = colors.main;
    ctx.fillRect(x + 6*px, y + 15*px, 14*px, 16*px);

    ctx.fillStyle = colors.dark;
    ctx.fillRect(x + 7*px, y + 16*px, 12*px, 4*px);
    ctx.fillRect(x + 7*px, y + 25*px, 12*px, 4*px);

    ctx.fillStyle = colors.accent;
    ctx.fillRect(x + 10*px, y + 20*px, 6*px, 3*px);

    ctx.fillStyle = colors.main;
    ctx.fillRect(x + 1*px, y + 16*px, 5*px, 12*px);
    ctx.fillRect(x + 20*px, y + 16*px, 5*px, 12*px);

    ctx.fillStyle = colors.dark;
    ctx.fillRect(x + 1*px, y + 17*px, 5*px, 2*px);
    ctx.fillRect(x + 20*px, y + 17*px, 5*px, 2*px);

    ctx.fillStyle = colors.main;
    ctx.fillRect(x + 7*px, y + 31*px, 5*px, 14*px);
    ctx.fillRect(x + 14*px, y + 31*px, 5*px, 14*px);

    ctx.fillStyle = colors.dark;
    ctx.fillRect(x + 7*px, y + 41*px, 5*px, 4*px);
    ctx.fillRect(x + 14*px, y + 41*px, 5*px, 4*px);

    ctx.fillStyle = colors.accent;
    ctx.fillRect(x + 11*px, y + 1*px, 4*px, 3*px);
  }

  drawAttack() {
    const colors = this.isPlayer1 
      ? { main: '#00aaff', accent: '#00ffff' }
      : { main: '#ff4444', accent: '#ffaa00' };

    const attackX = this.facing === 'right' 
      ? this.x + this.width 
      : this.x - this.attackRange;

    ctx.fillStyle = colors.accent;
    ctx.globalAlpha = 0.7;
    
    for (let i = 0; i < 3; i++) {
      ctx.fillRect(
        attackX + i * 20,
        this.y + 20 + Math.sin(Date.now() * 0.02 + i) * 5,
        15,
        40
      );
    }
    
    ctx.globalAlpha = 1;
  }

  update(opponent) {
    if (this.attackCooldown > 0) this.attackCooldown--;
    if (this.attackDuration > 0) {
      this.attackDuration--;
      if (this.attackDuration === 0) this.isAttacking = false;
    }
    if (this.hurtFlash > 0) this.hurtFlash--;

    this.vy += 0.8;
    this.y += this.vy;

    const groundY = canvas.height - 100 - this.height;
    if (this.y >= groundY) {
      this.y = groundY;
      this.vy = 0;
      this.grounded = true;
      this.isJumping = false;
    }

    if (this.x < 0) this.x = 0;
    if (this.x > canvas.width - this.width) this.x = canvas.width - this.width;

    if (this.isAttacking && this.attackDuration === 15) {
      this.checkAttackHit(opponent);
    }
  }

  checkAttackHit(opponent) {
    const attackX = this.facing === 'right' 
      ? this.x + this.width 
      : this.x - this.attackRange;

    const attackBox = {
      x: attackX,
      y: this.y,
      width: this.attackRange,
      height: this.height
    };

    if (this.isColliding(attackBox, opponent)) {
      if (opponent.isDefending) {
        opponent.takeDamage(Math.floor(this.attackDamage / 3));
      } else {
        opponent.takeDamage(this.attackDamage);
      }
    }
  }

  isColliding(box, mech) {
    return box.x < mech.x + mech.width &&
           box.x + box.width > mech.x &&
           box.y < mech.y + mech.height &&
           box.y + box.height > mech.y;
  }

  takeDamage(amount) {
    this.health -= amount;
    this.hurtFlash = 20;
    if (this.health < 0) this.health = 0;
  }

  attack() {
    if (this.attackCooldown === 0 && !this.isDefending) {
      this.isAttacking = true;
      this.attackDuration = 20;
      this.attackCooldown = 40;
    }
  }

  jump() {
    if (this.grounded && !this.isJumping) {
      this.vy = -15;
      this.grounded = false;
      this.isJumping = true;
    }
  }
}

const gameState = {
  running: true,
  winner: null,
  keys: new Map(),
  player1: new Mech(100, canvas.height - 180, '#00aaff', true),
  player2: new Mech(640, canvas.height - 180, '#ff4444', false)
};

function resetGame() {
  gameState.running = true;
  gameState.winner = null;
  gameState.player1 = new Mech(100, canvas.height - 180, '#00aaff', true);
  gameState.player2 = new Mech(640, canvas.height - 180, '#ff4444', false);
}

document.addEventListener('keydown', (e) => {
  gameState.keys.set(e.code, true);
  
  if (e.code === 'KeyR') {
    resetGame();
  }
  
  if (gameState.running) {
    if (e.code === 'Space') {
      e.preventDefault();
      gameState.player1.attack();
    }
    if (e.code === 'Enter') {
      e.preventDefault();
      gameState.player2.attack();
    }
  }
});

document.addEventListener('keyup', (e) => {
  gameState.keys.set(e.code, false);
});

function handleInput() {
  const p1 = gameState.player1;
  const p2 = gameState.player2;

  if (gameState.keys.get('KeyA')) {
    p1.x -= p1.speed;
    p1.facing = 'left';
  }
  if (gameState.keys.get('KeyD')) {
    p1.x += p1.speed;
    p1.facing = 'right';
  }
  if (gameState.keys.get('KeyW')) {
    p1.jump();
  }
  p1.isDefending = gameState.keys.get('KeyS') || false;

  if (gameState.keys.get('ArrowLeft')) {
    p2.x -= p2.speed;
    p2.facing = 'left';
  }
  if (gameState.keys.get('ArrowRight')) {
    p2.x += p2.speed;
    p2.facing = 'right';
  }
  if (gameState.keys.get('ArrowUp')) {
    p2.jump();
  }
  p2.isDefending = gameState.keys.get('ArrowDown') || false;
}

function checkWinner() {
  if (gameState.player1.health <= 0) {
    gameState.running = false;
    gameState.winner = '玩家2';
  } else if (gameState.player2.health <= 0) {
    gameState.running = false;
    gameState.winner = '玩家1';
  }
}

function drawBackground() {
  const gradient = ctx.createLinearGradient(0, 0, 0, canvas.height);
  gradient.addColorStop(0, '#0a0a1a');
  gradient.addColorStop(0.7, '#1a1a2e');
  gradient.addColorStop(1, '#16213e');
  ctx.fillStyle = gradient;
  ctx.fillRect(0, 0, canvas.width, canvas.height);

  ctx.fillStyle = '#ffffff';
  for (let i = 0; i < 50; i++) {
    const x = (i * 123) % canvas.width;
    const y = (i * 45) % (canvas.height - 200);
    const size = (i % 3) + 1;
    ctx.globalAlpha = 0.3 + (i % 5) * 0.1;
    ctx.fillRect(x, y, size, size);
  }
  ctx.globalAlpha = 1;

  ctx.fillStyle = '#0f0f23';
  ctx.fillRect(0, canvas.height - 100, canvas.width, 100);

  ctx.fillStyle = '#1a1a3a';
  for (let i = 0; i < canvas.width; i += 40) {
    ctx.fillRect(i, canvas.height - 100, 20, 4);
  }

  ctx.strokeStyle = '#2a2a4a';
  ctx.lineWidth = 4;
  ctx.strokeRect(0, canvas.height - 100, canvas.width, 100);
}

function drawHealthBars() {
  const barWidth = 200;
  const barHeight = 20;
  const padding = 30;

  ctx.fillStyle = '#333';
  ctx.fillRect(padding, padding, barWidth, barHeight);
  
  const p1HealthWidth = (gameState.player1.health / 100) * barWidth;
  ctx.fillStyle = '#00aaff';
  ctx.fillRect(padding, padding, p1HealthWidth, barHeight);
  
  ctx.strokeStyle = '#00ffff';
  ctx.lineWidth = 2;
  ctx.strokeRect(padding, padding, barWidth, barHeight);

  ctx.fillStyle = '#00ffff';
  ctx.font = '14px "Courier New"';
  ctx.fillText('玩家1', padding, padding - 5);

  const p2X = canvas.width - padding - barWidth;
  ctx.fillStyle = '#333';
  ctx.fillRect(p2X, padding, barWidth, barHeight);
  
  const p2HealthWidth = (gameState.player2.health / 100) * barWidth;
  ctx.fillStyle = '#ff4444';
  ctx.fillRect(p2X, padding, p2HealthWidth, barHeight);
  
  ctx.strokeStyle = '#ff6666';
  ctx.lineWidth = 2;
  ctx.strokeRect(p2X, padding, barWidth, barHeight);

  ctx.fillStyle = '#ff6666';
  ctx.textAlign = 'right';
  ctx.fillText('玩家2', canvas.width - padding, padding - 5);
  ctx.textAlign = 'left';
}

function drawWinner() {
  if (gameState.winner) {
    ctx.fillStyle = 'rgba(0, 0, 0, 0.7)';
    ctx.fillRect(0, 0, canvas.width, canvas.height);

    ctx.fillStyle = gameState.winner === '玩家1' ? '#00ffff' : '#ff6666';
    ctx.font = 'bold 48px "Courier New"';
    ctx.textAlign = 'center';
    ctx.fillText(`${gameState.winner} 获胜!`, canvas.width / 2, canvas.height / 2);

    ctx.font = '24px "Courier New"';
    ctx.fillStyle = '#ffffff';
    ctx.fillText('按 R 键重新开始', canvas.width / 2, canvas.height / 2 + 50);
    ctx.textAlign = 'left';
  }
}

function gameLoop() {
  drawBackground();

  if (gameState.running) {
    handleInput();
    gameState.player1.update(gameState.player2);
    gameState.player2.update(gameState.player1);
    checkWinner();
  }

  gameState.player1.draw();
  gameState.player2.draw();
  drawHealthBars();
  drawWinner();

  requestAnimationFrame(gameLoop);
}

gameLoop();
