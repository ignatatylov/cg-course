class GameController {
    constructor(gameModel, gameView, soundView) { 
        this.gameModel = gameModel;
        this.gameView = gameView;
        this.soundView = soundView; 
        this.lastTime = 0;
        this.keysPressed = {" ": false, "ArrowLeft": false, "ArrowRight": false, "ArrowUp": false};
     
        this.player = new Player(); 

        window.addEventListener('keydown', (event) => {
            if(!this.keysPressed[event.key]) {
                this.keysPressed[event.key] = true;
            }
        });

        window.addEventListener('keyup', (event) => {
            this.keysPressed[event.key] = false;
        });
    }

    #checkKeysPressed() {
        this.player.turnLeft = this.keysPressed["ArrowLeft"];
        this.player.turnRight = this.keysPressed["ArrowRight"];
        this.player.thrusting = this.keysPressed["ArrowUp"];
        this.player.shoot = this.keysPressed[" "];
    }

    #update(dt) {
        this.#checkKeysPressed();

        const actions = {shoot: false, blowShip: false, asteroidSplit: false, asteroidBlow: false};

        if (this.player.shoot) {
            actions.shoot = this.gameModel.publicShootBullet(this.player); 
        }

        this.gameModel.publicUpdateGame(dt, this.player);

        this.gameModel.publicShipCollisionTimer();

        const shipAction = this.gameModel.publicCheckShipCollision(this.player);

        switch (shipAction) {
            case 1:
                actions.blowShip = true;
                break;
            case 2:
                actions.asteroidSplit = true;
                break;
            case 3:
                actions.asteroidBlow = true;
                break;
        }

        const asteroidAction = this.gameModel.publicCheckBulletCollision();
        switch (asteroidAction) {
            case 1:
                actions.asteroidSplit = true;
                break;
            case 2:
                actions.asteroidBlow = true;
                break;
        }

        this.soundView.publicUseSound(actions);

        this.gameView.publicUpdate(dt, this.gameModel, this.player);

        this.gameModel.publicUpdateScoreAndLives();
    }

    #gameLoop(currentTime) {
        const deltaTime = (currentTime - this.lastTime) / 1000;
        this.#update(deltaTime);

        this.lastTime = currentTime;
        requestAnimationFrame(this.#gameLoop.bind(this));
    }

    publicStart() {
        requestAnimationFrame(this.#gameLoop.bind(this));
    }
}