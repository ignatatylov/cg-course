window.onload = function () {
    const canvas = document.getElementById("canvas");
    const ctx = canvas.getContext("2d");
    canvas.width = 400;
    canvas.height = 200;

    let time = 0;

    const letters = [
        { draw: drawA, x: 50, baseY: 150, phase: 0 },
        { draw: drawI, x: 120, baseY: 150, phase: Math.PI / 3 },
        { draw: drawB, x: 185, baseY: 150, phase: Math.PI / 1.5 }
    ];

    function drawA(x, y) {
        //испольховать трансформации у холста
        ctx.fillStyle = "red";
        ctx.beginPath();
        ctx.moveTo(x, y);
        ctx.lineTo(x + 30, y - 80);
        ctx.lineTo(x + 60, y);
        ctx.lineTo(x + 45, y);
        ctx.lineTo(x + 35, y - 15);
        ctx.lineTo(x + 25, y - 15);
        ctx.lineTo(x + 15, y);
        ctx.closePath();
        ctx.fill();

        ctx.fillStyle = "white";
        ctx.beginPath();
        ctx.moveTo(x + 35, y - 25);
        ctx.lineTo(x + 30, y - 35);
        ctx.lineTo(x + 25, y - 25);
        ctx.closePath();
        ctx.fill();
    }

    function drawI(x, y) {
        ctx.fillStyle = "blue";
        ctx.fillRect(x, y - 80, 50, 80);

        ctx.fillStyle = "white";
        ctx.beginPath();
        ctx.moveTo(x + 10, y - 80);
        ctx.lineTo(x + 10, y - 25);
        ctx.lineTo(x + 40, y - 80);
        ctx.closePath();
        ctx.fill();

        ctx.fillStyle = "white";
        ctx.beginPath();
        ctx.moveTo(x + 40, y);
        ctx.lineTo(x + 40, y - 55);
        ctx.lineTo(x + 10, y);
        ctx.closePath();
        ctx.fill();
    }

    function drawB(x, y) {
        ctx.fillStyle = "green";
        ctx.beginPath();
        ctx.moveTo(x, y - 80);
        ctx.lineTo(x + 20, y - 80);
        ctx.arcTo(x + 50, y - 80, x + 50, y - 40, 20);
        ctx.arcTo(x + 50, y, x + 20, y, 20);
        ctx.lineTo(x, y);
        ctx.closePath();
        ctx.fill();

        ctx.fillStyle = "white";
        ctx.beginPath();
        ctx.moveTo(x + 50, y - 45);
        ctx.lineTo(x + 40, y - 40);
        ctx.lineTo(x + 50, y - 35);
        ctx.closePath();
        ctx.fill();

        ctx.fillStyle = "white";
        ctx.beginPath();
        ctx.moveTo(x + 20, y - 60);
        ctx.arc(x + 20, y - 55, 10, Math.PI * 1.5, Math.PI * 0.5);
        ctx.arc(x + 20, y - 25, 10, Math.PI * 1.5, Math.PI * 0.5);
        ctx.fill();
    }

    function animate() {
        ctx.clearRect(0, 0, canvas.width, canvas.height);
        time += 0.05;

        letters.forEach(letter => {
            const bounce = Math.abs(Math.sin(time + letter.phase)) * 25;
            letter.draw(letter.x, letter.baseY - bounce);
        });

        requestAnimationFrame(animate);
    }

    animate();
};