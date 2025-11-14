class AlchemyModel {
  constructor() {
    this.elements = ["Огонь", "Вода", "Земля", "Воздух"];
    this.combinations = {
      "Огонь+Вода": "Пар",
      "Огонь+Земля": "Лава",
      "Воздух+Земля": "Пыль",
      "Огонь+Пыль": "Порох",
      "Огонь+Порох": "Взрыв",
      "Огонь+Воздух": "Энергия",
      "Энергия+Воздух": "Буря",
      "Лава+Вода": "Камень",
      "Огонь+Камень": "Металл",
      "Металл+Энергия": "Электричество",
      "Вода+Земля": "Болото",
      "Болото+Энергия": "Жизнь",
      "Электричество+Вода": "Кислород",
      "Электричество+Кислород": "Озон",
      "Пыль+Вода": "Грязь",
      "Пар+Земля": "Гейзер",
      "Вода+Камень": "Песок",
      "Огонь+Песок": "Стекло",
    };
  }

  combine(element1, element2) {
    const key1 = `${element1}+${element2}`;
    const key2 = `${element2}+${element1}`;
    return this.combinations[key1] || this.combinations[key2] || null;
  }

  addElement(element) {
    if (!this.elements.includes(element)) {
      this.elements.push(element);
    }
  }

  sortElements() {
    this.elements.sort();
  }
}

//должна быть модель для поля экспериментов
// soundView

class AlchemyView {
  constructor() {
    this.elementList = document.getElementById("open-elements");
    this.experimentField = document.getElementById("experiment-field");
    this.trashBin = document.getElementById("trash-bin");
    this.message = document.getElementById("message");
    this.sortButton = document.getElementById("sort");
    this.messageTimeout = null;
    
    this.sounds = {
      drop: new Audio("sounds/drop.mp3"),
      combineSuccess: new Audio("sounds/combine_success.mp3"),
      combineFail: new Audio("sounds/combine_fail.mp3"),
      explosion: new Audio("sounds/explosion.mp3"),
      trash: new Audio("sounds/trash.mp3"),
    };
  }

  playSound(sound) {
    if (this.sounds[sound]) {
      this.sounds[sound].currentTime = 0;
      this.sounds[sound].play();
    }
  }

  renderElements(elements) {
    this.elementList.innerHTML = "";
    elements.forEach((element) => {
      const img = this.createElementImage(element);
      this.elementList.appendChild(img);
    });
  }

  addElementToField(element) {
    const img = this.createElementImage(element);
    this.experimentField.appendChild(img);
    this.playSound("drop");

    if (element === "Взрыв") {
      this.triggerExplosion(img);
    }
  }

  removeElement(imgElement) {
    imgElement.remove();
  }

  displayMessage(text) {
    this.message.textContent = text;
    this.message.style.opacity = "1";

    if (this.messageTimeout) {
      clearTimeout(this.messageTimeout);
    }

    this.messageTimeout = setTimeout(() => {
      this.message.style.opacity = "0";
    }, 3000);
  }

  createElementImage(element) {
    const img = document.createElement("img");
    img.src = `img/${element}.png`;
    img.alt = element;
    img.classList.add("experiment-item");
    img.draggable = true;
    img.dataset.element = element;
    return img;
  }

  triggerExplosion(imgElement) {
    this.playSound("explosion");
    const explosion = document.createElement("div");
    explosion.classList.add("explosion");
    this.experimentField.appendChild(explosion);

    const rect = imgElement.getBoundingClientRect();
    explosion.style.left = `${rect.left + rect.width / 2 - 180}px`;
    explosion.style.top = `${rect.top + rect.height / 2 - 100}px`;

    setTimeout(() => {
      explosion.remove();
    }, 600);
  }
}

class AlchemyController {
  constructor(model, view) {
    this.model = model;
    this.view = view;
    this.draggedElement = null;
    this.init();
  }

  init() {
    this.view.renderElements(this.model.elements);
    this.setupEventListeners();
  }

  setupEventListeners() {
    this.view.elementList.addEventListener("dragstart", (event) => {
      if (event.target.tagName === "IMG") {
        this.draggedElement = event.target;
      }
    });

    this.view.experimentField.addEventListener("dragover", (event) => {
      event.preventDefault();
    });

    this.view.experimentField.addEventListener("drop", (event) => {
      event.preventDefault();
      
      const experimentItems = this.view.experimentField.getElementsByClassName("experiment-item");
      if (experimentItems.length >= 6) {
        this.view.displayMessage("Поле заполнено! Удалите элементы перед добавлением новых.");
        this.view.playSound("combineFail");
        this.draggedElement = null;
        return;
      }

      if (this.draggedElement && !event.target.classList.contains("experiment-item")) {
        const element = this.draggedElement.dataset.element;
        this.view.addElementToField(element);
        this.draggedElement = null;
      }

      if (this.draggedElement && event.target.classList.contains("experiment-item") && event.target !== this.draggedElement) {
        const element1 = this.draggedElement.dataset.element;
        const element2 = event.target.dataset.element;

        const result = this.model.combine(element1, element2);

        if (result) {
          this.model.addElement(result);
          this.view.displayMessage(`Создан новый элемент: ${result}`);
          this.view.renderElements(this.model.elements);
          this.view.addElementToField(result);
          this.view.removeElement(this.draggedElement);
          this.view.removeElement(event.target);
          this.draggedElement = null;
          this.view.playSound("combineSuccess");
          this.checkGameCompletion();
        } else {
          this.view.displayMessage("Несовместимые элементы!");
          this.view.playSound("combineFail");
        }
      }
    });

    this.view.experimentField.addEventListener("dragstart", (event) => {
      if (event.target.tagName === "IMG") {
        this.draggedElement = event.target;
      }
    });

    this.view.trashBin.addEventListener("dragover", (event) => {
      event.preventDefault();
    });

    this.view.trashBin.addEventListener("drop", (event) => {
      event.preventDefault();
      if (this.draggedElement) {
        this.view.removeElement(this.draggedElement);
        this.view.playSound("trash");
        this.draggedElement = null;
      }
    });

    this.view.sortButton.addEventListener("click", () => {
      this.model.sortElements();
      this.view.renderElements(this.model.elements);
    });
  }

  checkGameCompletion() {
    const totalPossibleElements = Object.values(this.model.combinations);
    const discoveredElements = this.model.elements;

    if (totalPossibleElements.every(el => discoveredElements.includes(el))) {
      this.view.displayMessage("Поздравляем! Вы открыли все элементы!");
    }
  }
}

const app = new AlchemyController(new AlchemyModel(), new AlchemyView());
