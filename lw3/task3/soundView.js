class SoundView {
    #playSound(soundId) {
        const sound = document.getElementById(soundId);
        if (sound) {
            sound.volume = 0.4;
            sound.currentTime = 0;
            sound.play();
        }
    }

    publicUseSound(actions) {
        if (actions.shoot) {
            this.#playSound('shoot');
        }

        if (actions.blowShip) {
            this.#playSound('ship_blow');
        }

        if (actions.asteroidSplit) {
            this.#playSound('asteroid_split');
        }

        if (actions.asteroidBlow) {
            this.#playSound('asteroid_blow');
        }
    }
}