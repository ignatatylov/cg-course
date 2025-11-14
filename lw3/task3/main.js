const canvas = document.getElementById('gameCanvas');
const soundView = new SoundView();
const gameModel = new GameModel();
const gameView = new GameView(canvas);
const gameController = new GameController(gameModel, gameView, soundView); 

function resizeCanvas() {
    canvas.width = window.innerWidth;
    canvas.height = window.innerHeight;
    gameModel.publicSetWindowSize(canvas.width, canvas.height);
    gameView.publicResize(canvas.width, canvas.height);
    if (gameModel.lives === 3 && gameModel.score === 0) {
         gameController.player.publicReset(canvas.width, canvas.height);
    }
}

resizeCanvas();

window.addEventListener('resize', resizeCanvas);

gameController.publicStart();