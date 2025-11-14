class Player {
    constructor() {
        this.angle = 0;
        this.position = { x: 400, y: 300 };
        this.width = 20;
        this.height = 30;
        this.velocity = { x: 0, y: 0 };
        this.thrusting = false;
        this.turnLeft = false;
        this.turnRight = false;
        this.shoot = false;
    }

    publicReset(WINDOW_WIDTH, WINDOW_HEIGHT) {
        this.position = { x: WINDOW_WIDTH / 2, y: WINDOW_HEIGHT / 2 }; 
        this.angle = 0;
        this.velocity = { x: 0, y: 0 };
        this.thrusting = false;
        this.turnLeft = false;
        this.turnRight = false;
        this.shoot = false;
    }
}