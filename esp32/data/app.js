"use strict";

const ROWS = ["1234567890", "QWERTYUIOP", "ASDFGHJKL", "ZXCVBNM"];
const SILENCE_MS = 6000;    // no message for this long means the ESP32 is gone
const RECONNECT_MS = 2000;
const RESULT_MS = 15000;    // give up on a key after this long
const RECENT_LENGTH = 12;
const MARKS = { sending: "…", received: "✓", failed: "✗" };

const esp32Status = document.getElementById("esp32");
const arduinoStatus = document.getElementById("arduino");
const recentList = document.getElementById("recent");
const buttons = {};
const waiting = new Map();  // key id -> { item, timer }

let socket = null;
let lastHeard = 0;
let nextId = 1;

function setStatus(element, text, kind) {
  element.className = `status ${kind}`;
  element.querySelector("strong").textContent = text;
}

function mark(item, state) {
  item.className = state;
  item.textContent = `${item.dataset.key} ${MARKS[state]}`;
  item.setAttribute("aria-label", `${item.dataset.key} ${state}`);
}

function finish(id, state) {
  const entry = waiting.get(id);
  if (!entry) return;
  clearTimeout(entry.timer);
  waiting.delete(id);
  mark(entry.item, state);
}

function sendKey(key) {
  const item = document.createElement("li");
  item.dataset.key = key;
  recentList.prepend(item);
  while (recentList.children.length > RECENT_LENGTH) recentList.lastChild.remove();

  if (!socket || socket.readyState !== WebSocket.OPEN) {
    mark(item, "failed");
    return;
  }
  const id = nextId++;
  mark(item, "sending");
  waiting.set(id, { item, timer: setTimeout(() => finish(id, "failed"), RESULT_MS) });
  socket.send(`K:${id}:${key}`);
}

function handleMessage(text) {
  lastHeard = Date.now();
  const [type, value] = text.split(":");
  if (type === "ARD") {
    const online = value === "1";
    setStatus(arduinoStatus, online ? "online" : "offline", online ? "good" : "bad");
  } else if (type === "ACK") {
    finish(Number(value), "received");
  } else if (type === "FAIL") {
    finish(Number(value), "failed");
  }
}

function connect() {
  const current = new WebSocket(`ws://${location.host}/ws`);
  socket = current;
  lastHeard = Date.now();
  current.onopen = () => {
    if (socket === current) setStatus(esp32Status, "online", "good");
  };
  current.onmessage = (event) => {
    if (socket === current) handleMessage(event.data);
  };
  current.onclose = () => disconnected(current);
}

// Runs once per connection, whether it closed or just went silent.
function disconnected(old) {
  if (socket !== old) return;
  socket = null;
  old.close();
  setStatus(esp32Status, "offline, reconnecting", "bad");
  setStatus(arduinoStatus, "unknown", "");
  for (const id of [...waiting.keys()]) finish(id, "failed");
  setTimeout(connect, RECONNECT_MS);
}

for (const letters of ROWS) {
  const row = document.createElement("div");
  row.className = "row";
  for (const key of letters) {
    const button = document.createElement("button");
    button.type = "button";
    button.textContent = key;
    button.addEventListener("click", () => sendKey(key));
    buttons[key] = button;
    row.append(button);
  }
  document.getElementById("keys").append(row);
}

document.addEventListener("keydown", (event) => {
  if (event.repeat || event.ctrlKey || event.altKey || event.metaKey) return;
  const key = event.key.toUpperCase();
  if (!/^[A-Z0-9]$/.test(key)) return;
  buttons[key].classList.add("pressed");
  setTimeout(() => buttons[key].classList.remove("pressed"), 120);
  sendKey(key);
});

setInterval(() => {
  if (socket && Date.now() - lastHeard > SILENCE_MS) disconnected(socket);
}, 1000);

connect();
