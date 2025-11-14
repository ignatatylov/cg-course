class GameModel {
    constructor() {
        this.WINDOW_HEIGHT = 600;
        this.WINDOW_WIDTH = 800;
        this.FRICTION = 0.99;
        this.ACCELERATION = 200.0;
        this.COLLISION_DURATION = 2.0;

        this.asteroids = [];
        this.bullets = [];
        this.score = 0;
        this.lives = 3;
        this.lastBulletTime = 0;
        this.bulletCooldown = 0.5;
        this.gameOver = false;
        this.spawnTimer = 0;
        this.isCollision = false;
        this.collisionTime = 0;
    }

    publicSetWindowSize(width, height) {
        this.WINDOW_WIDTH = width;
        this.WINDOW_HEIGHT = height;
    }

    #addAsteroid() {
        let side = Math.floor(Math.random() * 4);
        let x, y;

        switch (side) {
            case 0:
                x = Math.random() * this.WINDOW_WIDTH;
                y = -15;
                break;
            case 1:
                x = Math.random() * this.WINDOW_WIDTH;
                y = this.WINDOW_HEIGHT + 15;
                break;
            case 2:
                x = -15;
                y = Math.random() * this.WINDOW_HEIGHT;
                break;
            case 3:
                x = this.WINDOW_WIDTH + 15;
                y = Math.random() * this.WINDOW_HEIGHT;
                break;
        }

        let radius = 15 + Math.random() * 30;
        let velocity = this.#Vec2(Math.random() * 100.0 - 100.0 / 2, Math.random() * 100.0 - 100.0 / 2);
        let asteroid = {
            position: { x: x, y: y },
            radius: radius,
            velocity: velocity
        };
        this.asteroids.push(asteroid);
    }


    #spawnAsteroids(dt) {
        this.spawnTimer -= dt;
        if (this.spawnTimer <= 0.0 && this.asteroids.length <= 15) {
            this.#addAsteroid();
            this.spawnTimer = 0.5;
        }
    }

    publicUpdateGame(dt, player) {
        if (this.gameOver) return;

        this.#updatePlayerPosition(dt, player);

        this.#updateBullets(dt);

        this.#updateAsteroids(dt);

        this.#spawnAsteroids(dt);
    }

    #updatePlayerPosition(dt, player) {
        if (player.turnLeft) player.angle -= 75 * dt;
        if (player.turnRight) player.angle += 75 * dt;

        if (player.thrusting) {
            let rad = player.angle * Math.PI / 180.0;
            player.velocity.x += Math.cos(rad) * this.ACCELERATION * dt;
            player.velocity.y += Math.sin(rad) * this.ACCELERATION * dt;
        }

        player.velocity.x *= this.FRICTION;
        player.velocity.y *= this.FRICTION;

        player.position.x += player.velocity.x * dt;
        player.position.y += player.velocity.y * dt;

        player.position.x = (player.position.x + this.WINDOW_WIDTH) % this.WINDOW_WIDTH;
        player.position.y = (player.position.y + this.WINDOW_HEIGHT) % this.WINDOW_HEIGHT;
    }

    #updateBullets(dt) {
        this.bullets.forEach((bullet, index) => {
            bullet.position.x += bullet.velocity.x * dt;
            bullet.position.y += bullet.velocity.y * dt;

            if (bullet.position.x < 0 || bullet.position.x > this.WINDOW_WIDTH || bullet.position.y < 0 || bullet.position.y > this.WINDOW_HEIGHT) {
                this.bullets.splice(index, 1);
            }
        });
    }

    #updateAsteroids(dt) {
        this.asteroids.forEach((asteroid) => {
            asteroid.position.x += asteroid.velocity.x * dt;
            asteroid.position.y += asteroid.velocity.y * dt;

            asteroid.position.x = (asteroid.position.x + this.WINDOW_WIDTH) % this.WINDOW_WIDTH;
            asteroid.position.y = (asteroid.position.y + this.WINDOW_HEIGHT) % this.WINDOW_HEIGHT;
        });
    }

    #Vec2(x, y) {
        return { x: x, y: y };
    }

    #breakAsteroid(asteroid) {
        let numFragments = 2 + Math.floor(Math.random() * 2);
        for (let i = 0; i < numFragments; i++) {
            let newSize = asteroid.radius / 2;
            let newVelocity = this.#Vec2(
                asteroid.velocity.x + (Math.random() * 50 - 25),
                asteroid.velocity.y + (Math.random() * 50 - 25)
            );
            this.asteroids.push({
                position: { x: asteroid.position.x, y: asteroid.position.y },
                radius: newSize,
                velocity: newVelocity
            });
        }
    }

    #handleAsteroidDestruction(index) {
        let asteroid = this.asteroids[index];

        if (asteroid.radius > 15) {
            this.#breakAsteroid(asteroid);
            this.asteroids.splice(index, 1);
            return 1;
        } else {
            this.asteroids.splice(index, 1);
            return 2;
        }
    }

    publicShipCollisionTimer() {
        if (this.isCollision && (performance.now() / 1000 - this.collisionTime) >= this.COLLISION_DURATION) {
            this.isCollision = false;
        }
    }

    /**
     * Возвращает код события для контроллера:
     * 1 - Взрыв корабля/Game Over
     * 2 - Столкновение, астероид раскололся
     * 3 - Столкновение, астероид уничтожен (мелкий)
     * 0 - Столкновения нет или корабль неуязвим
     */
    publicCheckShipCollision(player) {
        if (this.isCollision) return 0;

        let action = 0;

        for (let index = 0; index < this.asteroids.length; index++) {
            const asteroid = this.asteroids[index];
            let dx = player.position.x - asteroid.position.x;
            let dy = player.position.y - asteroid.position.y;
            let distance = Math.sqrt(dx * dx + dy * dy);

            if (distance < asteroid.radius) {
                this.isCollision = true;
                this.collisionTime = performance.now() / 1000;
                this.lives--;
                this.score += 10;
                
                action = this.#handleAsteroidDestruction(index) + 1;

                if (this.lives <= 0) {
                    this.gameOver = true;
                    action = 1; // Game Over
                }
         
                break; 
            }
        }

        return action;
    }

    /**
     * Возвращает код события для контроллера:
     * 1 - Пуля попала, астероид раскололся
     * 2 - Пуля попала, астероид уничтожен (мелкий)
     * 0 - Попаданий нет
     */
    publicCheckBulletCollision() {
        let action = 0;
        const bulletsToRemove = new Set();
        
        for (let bulletIndex = 0; bulletIndex < this.bullets.length; bulletIndex++) {
            const bullet = this.bullets[bulletIndex];
            for (let asteroidIndex = 0; asteroidIndex < this.asteroids.length; asteroidIndex++) {
                const asteroid = this.asteroids[asteroidIndex];
                
                const dx = asteroid.position.x - bullet.position.x;
                const dy = asteroid.position.y - bullet.position.y;
                const distance = Math.sqrt(dx * dx + dy * dy);

                if (distance < asteroid.radius) {
                    action = this.#handleAsteroidDestruction(asteroidIndex);
                    bulletsToRemove.add(bulletIndex);
                    this.score += 10;
                    
                    break;
                }
            }
        }
        
        Array.from(bulletsToRemove).sort((a, b) => b - a).forEach(i => {
             this.bullets.splice(i, 1);
        });

        return action;
    }

    /**
     * Возвращает true, если выстрел произошел (для звука), иначе false.
     */
    publicShootBullet(player) {
        const currentTime = Date.now() / 1000;
        if (currentTime - this.lastBulletTime < this.bulletCooldown) return false;
        this.lastBulletTime = currentTime;

        const rad = player.angle * Math.PI / 180.0;

        const bullet = {
            position: { x: player.position.x, y: player.position.y },
            velocity: { x: Math.cos(rad) * 200.0, y: Math.sin(rad) * 200.0 }
        };
        this.bullets.push(bullet);

        return true;
    }

    publicUpdateScoreAndLives() {
        if (this.gameOver) {
            const scoreDisplay = document.getElementById('scoreDisplay');
            const popup = document.getElementById('gameOverPopup');

            scoreDisplay.textContent = this.score;
            popup.style.display = 'block';
        } else {
            document.getElementById('score').textContent = `Score: ${this.score}`;
        }
    }
}