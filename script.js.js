let groups = JSON.parse(localStorage.getItem("shelterGroups") || "[]");

const $ = id => document.getElementById(id);

function save() {
  localStorage.setItem("shelterGroups", JSON.stringify(groups));
}

function render() {
  const tbody = $("groupTable");
  tbody.innerHTML = "";
  groups.forEach(g => {
    tbody.innerHTML += `<tr><td>${g.id}</td><td>${escapeHtml(g.name)}</td><td>${g.people}</td><td>${g.priority}</td></tr>`;
  });
  $("emptyState").style.display = groups.length ? "none" : "block";
  $("groupCount").textContent = groups.length;
  $("totalPeople").textContent = groups.reduce((s, g) => s + g.people, 0);
  $("highestPriority").textContent = groups.length ? Math.max(...groups.map(g => g.priority)) : 0;
}

function escapeHtml(text) {
  return text.replace(/[&<>"']/g, c => ({'&':'&amp;','<':'&lt;','>':'&gt;','"':'&quot;',"'":'&#039;'}[c]));
}

$("groupForm").addEventListener("submit", e => {
  e.preventDefault();
  const id = Number($("id").value);
  const name = $("name").value.trim();
  const people = Number($("people").value);
  const priority = Number($("priority").value);

  if (groups.some(g => g.id === id)) return alert("This ID already exists.");
  if (people <= 0) return alert("Number of people must be greater than 0.");
  if (priority < 1 || priority > 100) return alert("Priority must be between 1 and 100.");

  groups.push({id, name, people, priority});
  save(); render(); e.target.reset();
});

function findLinear(id) {
  for (let i = 0; i < groups.length; i++) {
    if (groups[i].id === id) return groups[i];
  }
  return null;
}

function findBinary(id) {
  const arr = [...groups].sort((a,b) => a.id - b.id);
  let left = 0, right = arr.length - 1;
  while (left <= right) {
    const mid = Math.floor((left + right) / 2);
    if (arr[mid].id === id) return arr[mid];
    if (arr[mid].id < id) left = mid + 1;
    else right = mid - 1;
  }
  return null;
}

function showSearch(method) {
  const id = Number($("searchId").value);
  if (!id) return alert("Enter a Group ID.");
  const g = method === "linear" ? findLinear(id) : findBinary(id);
  $("searchResult").innerHTML = g
    ? `<strong>${method === "linear" ? "Linear" : "Binary"} Search: Group Found!</strong><br>
       ID: ${g.id} &nbsp; | &nbsp; Name: ${escapeHtml(g.name)} &nbsp; | &nbsp;
       People: ${g.people} &nbsp; | &nbsp; Priority: ${g.priority}`
    : `Group ID ${id} was not found.`;
}

$("linearBtn").onclick = () => showSearch("linear");
$("binaryBtn").onclick = () => showSearch("binary");

$("sortBtn").onclick = () => {
  groups.sort((a,b) => b.priority - a.priority);
  save(); render();
};

function capacityValue() {
  const capacity = Number($("capacity").value);
  if (!capacity || capacity <= 0 || capacity > 500) {
    alert("Enter a shelter capacity from 1 to 500.");
    return null;
  }
  return capacity;
}

function greedy(capacity) {
  const arr = [...groups].sort((a,b) => (b.priority/b.people) - (a.priority/a.people));
  let used = 0, value = 0, selected = [];
  for (const g of arr) {
    if (used + g.people <= capacity) {
      selected.push(g); used += g.people; value += g.priority;
    }
  }
  return {selected, used, value};
}

function dp(capacity) {
  const n = groups.length;
  const table = Array.from({length:n+1}, () => Array(capacity+1).fill(0));

  for (let i = 1; i <= n; i++) {
    const g = groups[i-1];
    for (let c = 0; c <= capacity; c++) {
      table[i][c] = table[i-1][c];
      if (g.people <= c) {
        const take = table[i-1][c-g.people] + g.priority;
        if (take > table[i][c]) table[i][c] = take;
      }
    }
  }

  let c = capacity, selected = [];
  for (let i = n; i >= 1; i--) {
    if (table[i][c] !== table[i-1][c]) {
      selected.push(groups[i-1]);
      c -= groups[i-1].people;
    }
  }
  selected.reverse();
  const used = selected.reduce((s,g) => s + g.people, 0);
  return {selected, used, value: table[n][capacity]};
}

function planHtml(title, result, capacity) {
  if (!result.selected.length) return `<div class="plan"><h3>${title}</h3>No group can fit inside the shelter.</div>`;
  return `<div class="plan">
    <h3>${title}</h3>
    <div class="badges">
      ${result.selected.map(g => `<span class="badge">#${g.id} ${escapeHtml(g.name)} — ${g.people} people, P${g.priority}</span>`).join("")}
    </div>
    <p><strong>People Accommodated:</strong> ${result.used} / ${capacity}</p>
    <p><strong>Total Priority:</strong> ${result.value}</p>
    <p><strong>Unused Capacity:</strong> ${capacity - result.used}</p>
  </div>`;
}

$("greedyBtn").onclick = () => {
  const c = capacityValue(); if (c === null) return;
  $("allocationResult").innerHTML = planHtml("Greedy Allocation", greedy(c), c);
};

$("dpBtn").onclick = () => {
  const c = capacityValue(); if (c === null) return;
  $("allocationResult").innerHTML = planHtml("Optimal Shelter Plan — Dynamic Programming", dp(c), c);
};

$("compareBtn").onclick = () => {
  const c = capacityValue(); if (c === null) return;
  const g = greedy(c), d = dp(c);
  let winner = d.value > g.value ? "DP found a better solution." :
               g.value > d.value ? "Greedy performed better for this input." :
               "Both algorithms produced the same value.";
  $("allocationResult").innerHTML = `
    <div class="plan">
      <h3>Algorithm Comparison</h3>
      <div class="compare">
        <div><strong>Greedy Total Priority</strong><br><span class="stat">${g.value}</span></div>
        <div><strong>DP Total Priority</strong><br><span class="stat">${d.value}</span></div>
      </div>
      <p class="winner">${winner}</p>
      ${d.value !== g.value ? `<p>Difference: ${Math.abs(d.value-g.value)} priority points.</p>` : ""}
    </div>`;
};

render();
