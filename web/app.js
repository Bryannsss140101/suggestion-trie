const [module, corpus] = await Promise.all(["trie.wasm", "corpus.txt"].map(async (file) => (await fetch(file)).arrayBuffer()));
const { instance } = await WebAssembly.instantiate(module);
const trie = instance.exports;

const CAPACITY = 1024;
const BRANCHES = 5;
const COLUMN = 40;
const ROW = 44;
const RADIUS = 16;
const small = matchMedia("(max-width: 900px)");
const text = document.getElementById("text");
const list = document.getElementById("suggestions");
const drawing = document.getElementById("trie");
let selected = -1;

function write(bytes) {
  const address = trie.buffer(Math.max(bytes.length, CAPACITY));
  new Uint8Array(trie.memory.buffer, address, bytes.length).set(bytes);
  return address;
}

function learn(bytes) {
  write(bytes);
  trie.learn(bytes.length);
}

function complete(query) {
  const bytes = new TextEncoder().encode(query);
  const address = write(bytes);
  const length = trie.complete(bytes.length, small.matches ? 6 : 8, CAPACITY);
  const lines = new TextDecoder().decode(new Uint8Array(trie.memory.buffer, address, length));
  return lines.split("\n").filter(Boolean);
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
  const { paddingLeft, paddingRight } = getComputedStyle(drawing.parentElement);
  const available = (drawing.parentElement.clientWidth - parseFloat(paddingLeft) - parseFloat(paddingRight)) / width;
  const scale = Math.max(1, Math.min(available, small.matches ? 1.15 : 1.5));
  drawing.setAttribute("width", width * scale);
  drawing.setAttribute("height", height * scale);
  drawing.setAttribute("aria-label", `Trie with ${words.join(", ") || "no suggestions"}`);
}

function update() {
  const query = text.value.toLowerCase().replace(/\s+/g, " ").trimStart();
  const suggestions = query ? complete(query) : [];
  list.replaceChildren(...suggestions.map((suggestion, i) => {
    const item = document.createElement("li");
    const rest = document.createElement("b");
    rest.textContent = suggestion.slice(query.length);
    item.append(query, rest);
    item.id = `suggestion-${i}`;
    item.role = "option";
    return item;
  }));
  text.setAttribute("aria-expanded", suggestions.length > 0);
  select(-1);

  // The trie shows the word being typed
  const start = query.lastIndexOf(" ") + 1;
  const words = new Set(suggestions.map((suggestion) => suggestion.slice(start).split(" ")[0]));
  draw([...words].slice(0, BRANCHES), query.length - start);
}

function select(index) {
  selected = index;
  [...list.children].forEach((item, i) => { item.ariaSelected = i === index; });
  if (index < 0) text.removeAttribute("aria-activedescendant");
  else text.setAttribute("aria-activedescendant", list.children[index].id);
}

// A chosen suggestion is learned again, so it goes up in the list
function choose(item) {
  text.value = item.textContent;
  learn(new TextEncoder().encode(text.value));
  text.focus();
  update();
}

list.addEventListener("click", (event) => {
  const item = event.target.closest("li");
  if (item) choose(item);
});

text.addEventListener("keydown", (event) => {
  const count = list.children.length;
  if (event.isComposing || count === 0) return;
  if (event.key === "ArrowDown") select(selected + 1 < count ? selected + 1 : 0);
  else if (event.key === "ArrowUp") select(selected > 0 ? selected - 1 : count - 1);
  else if (event.key === "Enter" && selected >= 0) choose(list.children[selected]);
  else return;
  event.preventDefault();
});

text.addEventListener("input", update);
small.addEventListener("change", update);

learn(new Uint8Array(corpus));
update();
