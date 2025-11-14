class GallowModel {
    constructor(words) {
        this.words = words;
        this.maxAttempts = 7;
        this.resetGame();
    }

    resetGame() {
        const randomIndex = Math.floor(Math.random() * this.words.length);
        this.word = this.words[randomIndex].word.toUpperCase();
        this.hint = this.words[randomIndex].hint;
        this.guessedLetters = [];
        this.wrongGuesses = 0;
    }

    checkLetter(letter) {
        if (this.guessedLetters.includes(letter) || this.wrongGuesses >= this.maxAttempts) {
            return false;
        }
        this.guessedLetters.push(letter);
        if (!this.word.includes(letter)) {
            this.wrongGuesses++;
            return false;
        }
        return true;
    }

    isGameOver() {
        return this.wrongGuesses >= this.maxAttempts;
    }

    isGameWon() {
        return this.word.split("").every(letter => this.guessedLetters.includes(letter));
    }

    getDisplayWord() {
        return this.word.split("").map(letter => (this.guessedLetters.includes(letter) ? letter : "_")).join(" ");
    }
}

class GallowView {
    constructor() {
        this.canvas = document.getElementById("canvas");
        this.ctx = this.canvas.getContext("2d");
        this.wordDisplay = document.getElementById("wordDisplay");
        this.hintDisplay = document.getElementById("hint");
        this.lettersContainer = document.getElementById("letters");
        this.bodyParts = [
            () => { 
                this.ctx.strokeStyle = "white";
                this.ctx.beginPath(); 
                this.ctx.arc(150, 100, 20, 0, Math.PI * 2); 
                this.ctx.stroke(); },
            () => { 
                this.ctx.strokeStyle = "white";
                this.ctx.moveTo(150, 120); 
                this.ctx.lineTo(150, 200); 
                this.ctx.stroke(); },
            () => { 
                this.ctx.strokeStyle = "white";
                this.ctx.moveTo(150, 140); 
                this.ctx.lineTo(120, 180); 
                this.ctx.stroke(); },
            () => { 
                this.ctx.strokeStyle = "white";
                this.ctx.moveTo(150, 140); 
                this.ctx.lineTo(180, 180); 
                this.ctx.stroke(); },
            () => { 
                this.ctx.strokeStyle = "white";
                this.ctx.moveTo(150, 200); 
                this.ctx.lineTo(120, 250); 
                this.ctx.stroke(); }, 
            () => { 
                this.ctx.strokeStyle = "white";
                this.ctx.moveTo(150, 200); 
                this.ctx.lineTo(180, 250); 
                this.ctx.stroke(); },
            () => { 
                this.ctx.strokeStyle = "white";
                this.ctx.moveTo(150, 80); 
                this.ctx.lineTo(150, 50); 
                this.ctx.lineTo(100, 50); 
                this.ctx.lineTo(100, 300); 
                this.ctx.moveTo(150, 50); 
                this.ctx.lineTo(100, 100); 
                this.ctx.stroke(); 
            }
        ];
    }

    clearCanvas() {
        this.ctx.clearRect(0, 0, this.canvas.width, this.canvas.height);
    }

    updateWordDisplay(word) {
        this.wordDisplay.textContent = word;
    }

    updateHint(hint) {
        this.hintDisplay.textContent = `${hint}`;
    }

    createLetterButtons(callback) {
        this.lettersContainer.innerHTML = "";
        "ABCDEFGHIJKLMNOPQRSTUVWXYZ".split("").forEach(letter => {
            const button = document.createElement("button");
            button.textContent = letter;
            button.onclick = () => callback(letter, button);
            this.lettersContainer.appendChild(button);
        });
    }

    disableLetterButton(button, correct) {
        button.disabled = true;
        button.style.background = correct ? "green" : "red";
    }

    drawBodyPart(index) {
        if (index < this.bodyParts.length) {
            this.bodyParts[index]();
        }
    }

    showMessage(message) {
        setTimeout(() => alert(message), 100);
    }
}

class GallowController {
    constructor(model, view) {
        this.model = model;
        this.view = view;
        this.initGame();
    }

    initGame() {
        this.model.resetGame();
        this.view.clearCanvas();
        this.view.updateHint(this.model.hint);
        this.view.updateWordDisplay(this.model.getDisplayWord());
        this.view.createLetterButtons((letter, button) => this.handleLetterClick(letter, button));
    }

    handleLetterClick(letter, button) {
        const correct = this.model.checkLetter(letter);
        this.view.disableLetterButton(button, correct);
        this.view.updateWordDisplay(this.model.getDisplayWord());

        if (!correct) {
            this.view.drawBodyPart(this.model.wrongGuesses - 1);
        }

        if (this.model.isGameWon()) {
            this.view.showMessage("Вы угадали слово!");
            setTimeout(() => this.initGame(), 2000);
        } else if (this.model.isGameOver()) {
            this.view.showMessage(`Вы проиграли! Слово: ${this.model.word}`);
            setTimeout(() => this.initGame(), 2000);
        }
    }
}

const words = [
    { word: "apple", hint: "A red or green fruit" },
    { word: "ocean", hint: "Large body of saltwater" },
    { word: "bridge", hint: "Structure to cross a river" }
];

const model = new GallowModel(words);
const view = new GallowView();
const controller = new GallowController(model, view);
