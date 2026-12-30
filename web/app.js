const [module, corpus] = await Promise.all(["trie.wasm", "corpus.txt"].map(async (file) => (await fetch(file)).arrayBuffer()));
const { instance } = await WebAssembly.instantiate(module);
const trie = instance.exports;

const CAPACITY = 256;
const COLUMN = 40;
const ROW = 44;
const RADIUS = 16;
const small = matchMedia("(max-width: 760px)");
const text = document.getElementById("text");
const drawing = document.getElementById("trie");
const buttons = document.querySelectorAll("#suggestions button");

function write(bytes) {
  const address = trie.buffer(Math.max(bytes.length, CAPACITY));
  new Uint8Array(trie.memory.buffer, address, bytes.length).set(bytes);
  return address;
}

function predict(before) {
  const bytes = new TextEncoder().encode(before);
  const address = write(bytes);
  const length = trie.predict(bytes.length, buttons.length, CAPACITY);
  const words = new TextDecoder().decode(new Uint8Array(trie.memory.buffer, address, length));
  return words.split("\n").filter(Boolean);
}

const textBefore = () => text.value.slice(0, text.selectionStart);
const currentWord = (before) => before.match(/[a-z]*$/i)[0];

function withCase(word, before) {
  const typed = currentWord(before);
  const start = before.slice(0, before.length - typed.length);
  const capital = typed ? /^[A-Z]/.test(typed) : /(^|[.!?\n])\s*$/.test(start);
  return capital || word === "i" ? word[0].toUpperCase() + word.slice(1) : word;
}

// Joins the words by their common prefixes, one row per final branch
function layout(words) {
  const root = { letter: "", x: 0, children: new Map() };
  for (const word of words) {
    let node = root;
    for (const letter of word) {
      if (!node.children.has(letter)) node.children.set(letter, { letter, x: node.x + COLUMN, parent: node, children: new Map() });
      node = node.children.get(letter);
    }
    node.end = true;
  }

  const nodes = [];
  let rows = 0;
  const place = (node) => {
    nodes.push(node);
    const children = [...node.children.values()];
    children.forEach(place);
    node.y = children.length ? (children[0].y + children.at(-1).y) / 2 : ROW * rows++;
  };
  place(root);
  return nodes;
}

function draw(words, typed) {
  const nodes = words.length ? layout(words) : [];
  const state = (node) => `${node.x <= typed * COLUMN ? "typed" : ""} ${node.end ? "end" : ""}`;
  const lines = nodes.filter((node) => node.parent).map((node) =>
    `<g class="${state(node)}"><line x1="${node.parent.x}" y1="${node.parent.y}" x2="${node.x}" y2="${node.y}"/></g>`);
  const circles = nodes.map((node) =>
    `<g class="${state(node)}" transform="translate(${node.x} ${node.y})"><circle r="${RADIUS}"/><text>${node.letter}</text></g>`);
  drawing.innerHTML = lines.join("") + circles.join("");

  const margin = RADIUS + 2;
  const width = Math.max(0, ...nodes.map((node) => node.x)) + 2 * margin;
  const height = Math.max(0, ...nodes.map((node) => node.y)) + 2 * margin;
  drawing.setAttribute("viewBox", `${-margin} ${-margin} ${width} ${height}`);
  const available = text.clientWidth / width;
  const scale = Math.max(1, Math.min(available, small.matches ? 1.15 : 1.5));
  drawing.setAttribute("width", width * scale);
  drawing.setAttribute("height", height * scale);
  drawing.setAttribute("aria-label", `Trie with ${words.join(", ") || "no suggestions"}`);
}

function update() {
  const before = textBefore();
  const words = predict(before);
  buttons.forEach((button, i) => {
    button.textContent = words[i] ? withCase(words[i], before) : "";
    button.disabled = !words[i];
  });
  draw(words, currentWord(before).length);
}

function accept(word) {
  const before = textBefore();
  const after = text.value.slice(text.selectionEnd);
  const start = before.length - currentWord(before).length;
  text.setRangeText(after.startsWith(" ") ? word : `${word} `, start, text.selectionEnd, "end");
  text.focus();
  update();
}

for (const button of buttons) button.addEventListener("click", () => accept(button.textContent));
text.addEventListener("input", update);
small.addEventListener("change", update);
document.addEventListener("selectionchange", () => { if (document.activeElement === text) update(); });

write(new Uint8Array(corpus));
trie.learn(corpus.byteLength);
text.setSelectionRange(text.value.length, text.value.length);
update();
