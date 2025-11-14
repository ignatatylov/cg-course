const canvas = document.getElementById("canvas");
const ctx = canvas.getContext("2d");

canvas.width = 600;
canvas.height = 400;

//избавить от глаболььных переменных
//и сделать два домика чтобы можно было таскать и использовать трансформации
let cloudX = 50;
let houseX = 200, houseY = 200;
let isDragging = false;
let offsetX, offsetY;

function drawHouse(x, y) {
    ctx.fillStyle = "#FF4500";
    ctx.fillRect(x, y, 200, 150);

    ctx.fillStyle = "#3E2723";
    ctx.fillRect(x + 50, y - 100, 30, 50);

    ctx.fillStyle = "#A52A2A";
    ctx.beginPath();
    ctx.moveTo(x - 20, y);
    ctx.lineTo(x + 100, y - 100);
    ctx.lineTo(x + 220, y);
    ctx.closePath();
    ctx.fill();
    ctx.stroke();

    ctx.fillStyle = "#654321";
    ctx.fillRect(x + 100, y + 70, 50, 80);
    ctx.fillStyle = "gold";
    ctx.beginPath();
    ctx.arc(x + 140, y + 110, 5, 0, Math.PI * 2);
    ctx.fill();

    ctx.fillStyle = "#ADD8E6";
    ctx.fillRect(x + 20, y + 40, 50, 50);
    ctx.strokeStyle = "black";
    ctx.lineWidth = 2;
    ctx.beginPath();
    ctx.moveTo(x + 20, y + 65);
    ctx.lineTo(x + 70, y + 65);
    ctx.moveTo(x + 45, y + 40);
    ctx.lineTo(x + 45, y + 90);
    ctx.stroke();
}

function drawFence(x, y) {
    ctx.fillStyle = "#8B4513";
    for (let i = 0; i < 10; i++) {
        ctx.fillRect(x - 100 + i * 30, y + 120, 20, 60);
    }
    ctx.fillRect(x - 100, y + 140, 280, 10);
}

function drawSun() {
    ctx.fillStyle = "yellow";
    ctx.beginPath();
    ctx.arc(500, 80, 40, 0, Math.PI * 2);
    ctx.fill();
}

function drawCloud(x, y) {
    ctx.fillStyle = "#f0f0f0";
    ctx.beginPath();
    ctx.arc(x, y, 20, 0, Math.PI * 2);
    ctx.arc(x + 25, y - 10, 25, 0, Math.PI * 2);
    ctx.arc(x + 50, y, 20, 0, Math.PI * 2);
    ctx.fill();
}

function animate() {
    ctx.clearRect(0, 0, canvas.width, canvas.height);

    drawSun();
    drawHouse(houseX, houseY);
    drawFence(houseX, houseY);

    drawCloud(cloudX, 50);
    drawCloud(cloudX + 100, 80);

    cloudX += 0.5;
    if (cloudX > canvas.width) cloudX = -50;

    requestAnimationFrame(animate);
}

//чтобы не отрывалось при выходе за canvas
//отлавливать потерю фокуса
canvas.addEventListener("mousedown", (e) => {
    const mouseX = e.offsetX;
    const mouseY = e.offsetY;

    if (mouseX > houseX && mouseX < houseX + 200 && mouseY > houseY && mouseY < houseY + 150) {
        isDragging = true;
        offsetX = mouseX - houseX;
        offsetY = mouseY - houseY;
    }
});

canvas.addEventListener("mousemove", (e) => {
    if (isDragging) {
        houseX = e.offsetX - offsetX;
        houseY = e.offsetY - offsetY;
    }
});

canvas.addEventListener("mouseup", () => {
    isDragging = false;
});

canvas.addEventListener("mouseleave", () => {
    isDragging = false;
});

animate();