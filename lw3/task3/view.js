class GameView {
    constructor(canvas) {
        this.gl = canvas.getContext('webgl');
        this.WINDOW_WIDTH = canvas.width;
        this.WINDOW_HEIGHT = canvas.height;
        this.projectionMatrix = mat4.create();
        this.modelViewMatrix = mat4.create();
        this.livesContainer = document.getElementById('lives-container');
        this.restartListenerAdded = false;
        this.flashRate = 0.1;
        this.flashTimer = 0; 

        if (!this.gl) {
            alert("WebGL не инициализирован, обновите браузер");
            return;
        }

        mat4.ortho(this.projectionMatrix, 0, this.WINDOW_WIDTH, this.WINDOW_HEIGHT, 0, -1, 1);
        this.gl.viewport(0, 0, this.WINDOW_WIDTH, this.WINDOW_HEIGHT);
        this.gl.clearColor(0.0, 0.0, 0.0, 1.0);
        this.gl.enable(this.gl.BLEND);
        this.gl.blendFunc(this.gl.SRC_ALPHA, this.gl.ONE_MINUS_SRC_ALPHA);
        this.gl.clear(this.gl.COLOR_BUFFER_BIT);

        this.vertexShaderSource = `
            attribute vec2 a_position;
            uniform mat4 u_modelViewMatrix;
            uniform mat4 u_projectionMatrix;
            void main() {
                gl_Position = u_projectionMatrix * u_modelViewMatrix * vec4(a_position, 0.0, 1.0);
            }
        `;

        this.fragmentShaderSource = `
            precision mediump float;
            void main() {
                gl_FragColor = vec4(1.0, 1.0, 1.0, 1.0); // Всегда белый цвет (рамка)
            }
        `;
        
        this.shaderProgram = this.#createShaderProgram(this.vertexShaderSource, this.fragmentShaderSource); 

        this.positionLocation = this.gl.getAttribLocation(this.shaderProgram, 'a_position');
        this.uModelViewMatrix = this.gl.getUniformLocation(this.shaderProgram, 'u_modelViewMatrix');
        this.uProjectionMatrix = this.gl.getUniformLocation(this.shaderProgram, 'u_projectionMatrix');

        if (this.positionLocation === -1 || !this.uModelViewMatrix || !this.uProjectionMatrix) {
            console.error("Failed to get shader variable locations");
        }
    }

    publicResize(width, height) {
        this.WINDOW_WIDTH = width;
        this.WINDOW_HEIGHT = height;
        mat4.ortho(this.projectionMatrix, 0, this.WINDOW_WIDTH, this.WINDOW_HEIGHT, 0, -1, 1);
        this.gl.viewport(0, 0, this.WINDOW_WIDTH, this.WINDOW_HEIGHT);
    }
    
    #drawShip(player) {
        this.gl.useProgram(this.shaderProgram);

        mat4.identity(this.modelViewMatrix);
        mat4.translate(this.modelViewMatrix, this.modelViewMatrix, [player.position.x, player.position.y, 0]);
        mat4.rotateZ(this.modelViewMatrix, this.modelViewMatrix, player.angle * Math.PI / 180.0);

        const vertices = [
            15, 0,
            -10, 10,
            -10, -10
        ];

        const buffer = this.gl.createBuffer();
        this.gl.bindBuffer(this.gl.ARRAY_BUFFER, buffer);
        this.gl.bufferData(this.gl.ARRAY_BUFFER, new Float32Array(vertices), this.gl.STATIC_DRAW);

        this.gl.uniformMatrix4fv(this.uModelViewMatrix, false, this.modelViewMatrix);
        this.gl.uniformMatrix4fv(this.uProjectionMatrix, false, this.projectionMatrix);

        this.gl.vertexAttribPointer(this.positionLocation, 2, this.gl.FLOAT, false, 0, 0);
        this.gl.enableVertexAttribArray(this.positionLocation);
        
        this.gl.drawArrays(this.gl.LINE_LOOP, 0, 3);
    }

    #drawAsteroids(asteroids) {
        asteroids.forEach((asteroid) => {
            const segments = 12;
            const angleStep = (2 * Math.PI) / segments;
            const vertices = [];

            for (let i = 0; i < segments; i++) {
                let angle = i * angleStep;
                let x = asteroid.radius * Math.cos(angle);
                let y = asteroid.radius * Math.sin(angle);
                vertices.push(x, y);
            }

            this.#renderObject(vertices, asteroid.position.x, asteroid.position.y, this.gl.LINE_LOOP);
        });
    }

    #drawBullets(bullets) {
        bullets.forEach((bullet) => {
            const size = 2;
            const vertices = new Float32Array([
                -size, -size,
                size, -size,
                -size, size,
                size, size
            ]);

            this.#renderObject(vertices, bullet.position.x, bullet.position.y, this.gl.TRIANGLE_STRIP);
        });
    }

    #renderObject(vertices, x, y, mode) {
        this.gl.useProgram(this.shaderProgram);
        const buffer = this.gl.createBuffer();
        this.gl.bindBuffer(this.gl.ARRAY_BUFFER, buffer);
        this.gl.bufferData(this.gl.ARRAY_BUFFER, new Float32Array(vertices), this.gl.STATIC_DRAW);

        this.gl.vertexAttribPointer(this.positionLocation, 2, this.gl.FLOAT, false, 0, 0);
        this.gl.enableVertexAttribArray(this.positionLocation);

        mat4.identity(this.modelViewMatrix);
        mat4.translate(this.modelViewMatrix, this.modelViewMatrix, [x, y, 0]);

        this.gl.uniformMatrix4fv(this.uModelViewMatrix, false, this.modelViewMatrix);
        this.gl.uniformMatrix4fv(this.uProjectionMatrix, false, this.projectionMatrix);

        this.gl.drawArrays(mode, 0, vertices.length / 2);
    }
    
    #createShaderProgram(vertexSource, fragmentSource) { 
        const vertexShader = this.#compileShader(this.gl.VERTEX_SHADER, vertexSource);
        const fragmentShader = this.#compileShader(this.gl.FRAGMENT_SHADER, fragmentSource);

        const shaderProgram = this.gl.createProgram();
        this.gl.attachShader(shaderProgram, vertexShader);
        this.gl.attachShader(shaderProgram, fragmentShader);
        this.gl.linkProgram(shaderProgram);

        if (!this.gl.getProgramParameter(shaderProgram, this.gl.LINK_STATUS)) {
            console.error('ERROR linking program: ', this.gl.getProgramInfoLog(shaderProgram));
            this.gl.deleteProgram(shaderProgram);
            return null;
        }

        return shaderProgram;
    }

    #compileShader(type, source) { 
        const shader = this.gl.createShader(type);
        this.gl.shaderSource(shader, source);
        this.gl.compileShader(shader);

        if (!this.gl.getShaderParameter(shader, this.gl.COMPILE_STATUS)) {
            console.error('ERROR compiling shader: ', this.gl.getShaderInfoLog(shader));
            this.gl.deleteShader(shader);
            return null;
        }

        return shader;
    }

    #drawLives(lives) {
        this.livesContainer.innerHTML = ''; 

        const shipShape = [ 
            [15, 0],
            [-10, 10],
            [-10, -10]
        ];
        
        for (let i = 0; i < lives; i++) {
            const iconCanvas = document.createElement('canvas');
            iconCanvas.className = 'life-icon';
            iconCanvas.width = 30; 
            iconCanvas.height = 30;
            this.livesContainer.appendChild(iconCanvas);
            
            const ctx = iconCanvas.getContext('2d');

            if (ctx) {
                ctx.save();
                
                ctx.translate(15, 15); 
                ctx.rotate(90 * Math.PI / 180.0); 
                
                ctx.strokeStyle = 'white';
                ctx.lineWidth = 1;

                ctx.beginPath();
                ctx.moveTo(shipShape[0][0], shipShape[0][1]);
                ctx.lineTo(shipShape[1][0], shipShape[1][1]);
                ctx.lineTo(shipShape[2][0], shipShape[2][1]);
                ctx.closePath();
                
                ctx.stroke();

                ctx.restore();
            }
        }
    }

    publicUpdate(dt, gameModel, player) {
        this.gl.clear(this.gl.COLOR_BUFFER_BIT);

        if (gameModel.isCollision) {
            this.flashTimer += dt;
            const flashVisible = (Math.floor(this.flashTimer / this.flashRate) % 2) === 0;
            
            if (flashVisible) {
                this.#drawShip(player);
            }
        } else {
            this.#drawShip(player);
            this.flashTimer = 0;
        }

        this.#drawAsteroids(gameModel.asteroids);

        this.#drawBullets(gameModel.bullets);

        this.#drawLives(gameModel.lives);

        if (gameModel.gameOver) {
            const restartButton = document.getElementById('restartButton')
            const popup = document.getElementById('gameOverPopup');
            
            if (!this.restartListenerAdded) {
                restartButton.addEventListener('click', () => {
                    player.publicReset(gameModel.WINDOW_WIDTH, gameModel.WINDOW_HEIGHT);

                    gameModel.asteroids = [];
                    gameModel.bullets = [];
                    gameModel.spawnTimer = 0;
                    gameModel.score = 0;
                    gameModel.lives = 3;
                    gameModel.lastTime = 0;
                    gameModel.isCollision = false; // Добавлено: сброс неуязвимости
                    gameModel.publicUpdateScoreAndLives();
                    gameModel.gameOver = false;
                    popup.style.display = 'none';
                    this.livesContainer.innerHTML = ''; 
                });
                this.restartListenerAdded = true;
            }
        }
    }
}