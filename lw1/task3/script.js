const canvas = document.getElementById("canvas");
const ctx = canvas.getContext("2d");

canvas.width = 500;
canvas.height = 500;

function putPixel(x, y, color) {
    if (x >= 0 && x < canvas.width && y >= 0 && y < canvas.height) {
        ctx.fillStyle = color;
        ctx.fillRect(x, y, 1, 1);
    }
}

function drawCircle(xc, yc, r, color) {
    let x = 0;
    let y = r;
    let d = 1 - 2 * r;
    let err = 0;

    function drawSymmetricPixels(xc, yc, x, y) {
        putPixel(xc + x, yc + y, color);
        putPixel(xc - x, yc + y, color);

        putPixel(xc + x, yc - y, color);
        putPixel(xc - x, yc - y, color);

        putPixel(xc + y, yc + x, color);
        putPixel(xc - y, yc + x, color);

        putPixel(xc + y, yc - x, color);
        putPixel(xc - y, yc - x, color);
    }

    //исправить алгоритм рисования
    while (y >= x) {
        drawSymmetricPixels(xc, yc, x, y);
        err = 2 * (d + y) - 1;

        if ((d < 0) && (err <= 0)) {
            x++;
            d += 2 * x + 1;
            continue;
        }

        if ((d > 0) && (err > 0)) {
            y--;
            d -= 2 * y + 1;
            continue;
        }

        x++;
        y++;
        d += 2 * (x - y);

        // x++;
        // if (d > 0) {
        //     y--;
        //     d += 4 * (x - y) + 10;
        // } else {
        //     d += 4 * x + 6;
        // }
    }
}

drawCircle(100, 150, 50, "red");
drawCircle(20, 50, 10, "red");