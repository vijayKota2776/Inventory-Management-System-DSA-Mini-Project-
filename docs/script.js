/**
 * ============================================================================
 * Project: Inventory Management System (DSA Mini Project)
 * Script: script.js
 * Language: Vanilla JavaScript (ES6+)
 * Description: Interactive DSA Visualizers, Educational Simulation & Viva Accordion
 * ============================================================================
 */

document.addEventListener('DOMContentLoaded', () => {

  // ==========================================================================
  // MODULE 1: INVENTORY EDUCATIONAL SIMULATION (SECTION 2)
  // ==========================================================================
  const initialProducts = [
    { id: 101, name: "Mechanical Keyboard", quantity: 25 },
    { id: 102, name: "Wireless Mouse", quantity: 40 },
    { id: 103, name: "USB-C Hub", quantity: 12 },
    { id: 104, name: "Gaming Monitor 27-inch", quantity: 50 },
    { id: 105, name: "Noise Cancelling Headphones", quantity: 8 }
  ];

  let simProducts = JSON.parse(JSON.stringify(initialProducts));
  let simPrefixSum = [];

  function computeSimPrefixSum() {
    simPrefixSum = [0];
    for (let i = 0; i < simProducts.length; i++) {
      simPrefixSum.push(simPrefixSum[i] + simProducts[i].quantity);
    }
  }

  function renderSimTable(highlightIndices = []) {
    computeSimPrefixSum();
    const tbody = document.getElementById('simTableBody');
    if (!tbody) return;
    tbody.innerHTML = '';

    simProducts.forEach((p, idx) => {
      const tr = document.createElement('tr');
      if (highlightIndices.includes(idx)) {
        tr.style.backgroundColor = 'rgba(56, 189, 248, 0.15)';
      }

      const statusBadge = p.quantity === 0
        ? '<span class="complexity-pill" style="background: rgba(244,63,94,0.15); color: #f43f5e; border: 1px solid rgba(244,63,94,0.3);">OUT OF STOCK</span>'
        : '<span class="complexity-pill c-o1">IN STOCK</span>';

      tr.innerHTML = `
        <td><span class="code-badge">[${idx}]</span></td>
        <td><strong>#${p.id}</strong></td>
        <td>${p.name}</td>
        <td><strong>${p.quantity}</strong> units</td>
        <td><span class="code-badge">prefix[${idx + 1}] = ${simPrefixSum[idx + 1]}</span></td>
        <td>${statusBadge}</td>
      `;
      tbody.appendChild(tr);
    });

    const totalStock = simPrefixSum[simPrefixSum.length - 1] || 0;
    const statsEl = document.getElementById('simSummaryStats');
    if (statsEl) {
      statsEl.textContent = `Items: ${simProducts.length} | Total Stock: ${totalStock} units`;
    }
  }

  function logSim(msg, type = 'info') {
    const logEl = document.getElementById('simLog');
    if (!logEl) return;
    const time = new Date().toLocaleTimeString();
    let coloredMsg = msg;
    if (type === 'success') coloredMsg = `<span class="log-success">${msg}</span>`;
    else if (type === 'warn') coloredMsg = `<span class="log-warn">${msg}</span>`;
    else if (type === 'highlight') coloredMsg = `<span class="log-highlight">${msg}</span>`;

    logEl.innerHTML = `[${time}] ${coloredMsg}<br>` + logEl.innerHTML;
  }

  // Simulation: Add Product (Ordered Insertion)
  const btnSimAdd = document.getElementById('simBtnAdd');
  if (btnSimAdd) {
    btnSimAdd.addEventListener('click', () => {
      const idInput = document.getElementById('simAddId');
      const nameInput = document.getElementById('simAddName');
      const qtyInput = document.getElementById('simAddQty');

      const id = parseInt(idInput.value, 10);
      const name = nameInput.value.trim();
      const qty = parseInt(qtyInput.value, 10);

      if (isNaN(id) || id <= 0) {
        logSim("Validation Error: Product ID must be a positive integer.", "warn");
        return;
      }
      if (!name) {
        logSim("Validation Error: Product Name cannot be empty.", "warn");
        return;
      }
      if (isNaN(qty) || qty < 0) {
        logSim("Validation Error: Quantity cannot be negative.", "warn");
        return;
      }

      // Check duplicate ID
      const dup = simProducts.find(p => p.id === id);
      if (dup) {
        logSim(`Duplicate Key Error: Product with ID ${id} already exists! Addition rejected.`, "warn");
        return;
      }

      // Ordered insertion: find index where prod.id > id
      let insertIdx = simProducts.findIndex(p => p.id > id);
      if (insertIdx === -1) insertIdx = simProducts.length;

      simProducts.splice(insertIdx, 0, { id, name, quantity: qty });
      renderSimTable([insertIdx]);
      logSim(`Ordered Insertion: Product #${id} ("${name}") placed at index [${insertIdx}] in O(log n) search + O(n) shift.`, "success");

      idInput.value = '';
      nameInput.value = '';
      qtyInput.value = '';
    });
  }

  // Simulation: Update Stock
  const btnSimUpdate = document.getElementById('simBtnUpdate');
  if (btnSimUpdate) {
    btnSimUpdate.addEventListener('click', () => {
      const id = parseInt(document.getElementById('simUpdateId').value, 10);
      const delta = parseInt(document.getElementById('simUpdateDelta').value, 10);

      if (isNaN(id) || isNaN(delta)) {
        logSim("Input Error: Please provide valid integer Product ID and Stock Delta.", "warn");
        return;
      }

      const idx = simProducts.findIndex(p => p.id === id);
      if (idx === -1) {
        logSim(`Lookup Error: Product ID #${id} not found in inventory.`, "warn");
        return;
      }

      const currentQty = simProducts[idx].quantity;
      const newQty = currentQty + delta;
      if (newQty < 0) {
        logSim(`Invariant Violation: Cannot deduct ${-delta} units. Stock is only ${currentQty}. Negative stock prevented.`, "warn");
        return;
      }

      simProducts[idx].quantity = newQty;
      renderSimTable([idx]);
      logSim(`Stock Updated: Product #${id} stock changed: ${currentQty} &rarr; ${newQty}. Prefix sum rebuilt.`, "success");
    });
  }

  // Simulation: Binary Search
  const btnSimSearch = document.getElementById('simBtnSearch');
  if (btnSimSearch) {
    btnSimSearch.addEventListener('click', () => {
      const id = parseInt(document.getElementById('simSearchId').value, 10);
      if (isNaN(id)) {
        logSim("Input Error: Please enter a Product ID to search.", "warn");
        return;
      }

      // Execute simulated binary search
      let left = 0, right = simProducts.length - 1, foundIdx = -1;
      let comparisons = 0;
      while (left <= right) {
        comparisons++;
        let mid = Math.floor(left + (right - left) / 2);
        if (simProducts[mid].id === id) {
          foundIdx = mid;
          break;
        } else if (simProducts[mid].id < id) {
          left = mid + 1;
        } else {
          right = mid - 1;
        }
      }

      if (foundIdx !== -1) {
        renderSimTable([foundIdx]);
        logSim(`Binary Search Found: Product #${id} ("${simProducts[foundIdx].name}") at index [${foundIdx}] with ${simProducts[foundIdx].quantity} units in ${comparisons} comparison(s) [O(log n)].`, "success");
      } else {
        renderSimTable([]);
        logSim(`Binary Search Not Found: Product #${id} does not exist in inventory after ${comparisons} comparison(s).`, "warn");
      }
    });
  }

  // Simulation: Range Stock Query
  const btnSimRange = document.getElementById('simBtnRange');
  if (btnSimRange) {
    btnSimRange.addEventListener('click', () => {
      let startId = parseInt(document.getElementById('simRangeStart').value, 10);
      let endId = parseInt(document.getElementById('simRangeEnd').value, 10);

      if (isNaN(startId) || isNaN(endId)) {
        logSim("Input Error: Please provide both Start and End Product IDs.", "warn");
        return;
      }

      if (startId > endId) {
        logSim(`Boundary Inversion: startId (${startId}) > endId (${endId}). Swapping automatically.`, "highlight");
        [startId, endId] = [endId, startId];
      }

      // Find boundaries via binary search simulation
      let leftIdx = simProducts.findIndex(p => p.id >= startId);
      if (leftIdx === -1) {
        logSim(`Range Query [${startId}..${endId}]: No products found in this range. Total = 0 units.`, "warn");
        renderSimTable([]);
        return;
      }

      let rightIdx = -1;
      for (let i = simProducts.length - 1; i >= 0; i--) {
        if (simProducts[i].id <= endId) {
          rightIdx = i;
          break;
        }
      }

      if (rightIdx === -1 || leftIdx > rightIdx) {
        logSim(`Range Query [${startId}..${endId}]: Zero items fall within range. Total = 0 units.`, "warn");
        renderSimTable([]);
        return;
      }

      const highlighted = [];
      for (let i = leftIdx; i <= rightIdx; i++) highlighted.push(i);

      computeSimPrefixSum();
      const sum = simPrefixSum[rightIdx + 1] - simPrefixSum[leftIdx];
      renderSimTable(highlighted);

      logSim(`Range Stock Query [${startId}..${endId}]: Matched products #${simProducts[leftIdx].id} to #${simProducts[rightIdx].id} (indices [${leftIdx}..${rightIdx}]). Formula: prefix[${rightIdx + 1}] - prefix[${leftIdx}] = ${simPrefixSum[rightIdx + 1]} - ${simPrefixSum[leftIdx]} = <strong>${sum} units</strong> [O(log n)].`, "success");
    });
  }

  // Simulation: Total Stock
  const btnSimTotal = document.getElementById('simBtnTotal');
  if (btnSimTotal) {
    btnSimTotal.addEventListener('click', () => {
      computeSimPrefixSum();
      const total = simPrefixSum[simPrefixSum.length - 1] || 0;
      logSim(`Total Stock Query: <strong>${total} units</strong> across all ${simProducts.length} products. Evaluated in O(1) via prefixSum[${simPrefixSum.length - 1}].`, "success");
    });
  }

  // Simulation: Reset
  const btnSimReset = document.getElementById('simBtnReset');
  if (btnSimReset) {
    btnSimReset.addEventListener('click', () => {
      simProducts = JSON.parse(JSON.stringify(initialProducts));
      renderSimTable();
      logSim("Simulation data reset to default 5 sample products.", "highlight");
    });
  }

  renderSimTable();


  // ==========================================================================
  // MODULE 2: VECTOR DYNAMIC ARRAY GROWTH SIMULATION (SECTION 3)
  // ==========================================================================
  let vecItems = [];
  let vecCapacity = 0;

  function updateVecVisualizer(logMsg = "") {
    const track = document.getElementById('vecTrack');
    const statsEl = document.getElementById('vecStats');
    const logEl = document.getElementById('vecLog');
    if (!track) return;

    track.innerHTML = '';
    for (let i = 0; i < vecCapacity; i++) {
      const node = document.createElement('div');
      node.className = 'array-node';
      const hasItem = i < vecItems.length;

      node.innerHTML = `
        <span class="node-idx">[${i}]</span>
        <div class="node-id" style="color: ${hasItem ? 'var(--accent-cyan)' : 'var(--text-dim)'};">
          ${hasItem ? '#' + vecItems[i] : '&empty;'}
        </div>
        <div class="node-val">${hasItem ? 'Occupied' : 'Allocated'}</div>
      `;

      if (!hasItem) {
        node.style.opacity = '0.35';
        node.style.borderStyle = 'dashed';
      }
      track.appendChild(node);
    }

    const loadFactor = vecCapacity > 0 ? Math.round((vecItems.length / vecCapacity) * 100) : 0;
    if (statsEl) {
      statsEl.textContent = `Size: ${vecItems.length} | Capacity: ${vecCapacity} | Load Factor: ${loadFactor}%`;
    }

    if (logMsg && logEl) {
      const time = new Date().toLocaleTimeString();
      logEl.innerHTML = `[${time}] ${logMsg}<br>` + logEl.innerHTML;
    }
  }

  const btnVecPush = document.getElementById('vecBtnPush');
  if (btnVecPush) {
    btnVecPush.addEventListener('click', () => {
      let reallocated = false;
      if (vecItems.length === vecCapacity) {
        const oldCap = vecCapacity;
        vecCapacity = vecCapacity === 0 ? 1 : vecCapacity * 2;
        reallocated = true;
        updateVecVisualizer(`<span class="log-warn">HEAP REALLOCATION: Vector capacity exceeded (${vecItems.length}/${oldCap}). Geometric doubling triggered: new capacity = ${vecCapacity} slots.</span>`);
      }
      const newItemId = 100 + vecItems.length + 1;
      vecItems.push(newItemId);
      updateVecVisualizer(`pushed #${newItemId} &rarr; size: ${vecItems.length}, capacity: ${vecCapacity}`);
    });
  }

  const btnVecPop = document.getElementById('vecBtnPop');
  if (btnVecPop) {
    btnVecPop.addEventListener('click', () => {
      if (vecItems.length === 0) {
        updateVecVisualizer("Underflow: Vector is already empty.");
        return;
      }
      const removed = vecItems.pop();
      updateVecVisualizer(`popped #${removed} &rarr; size: ${vecItems.length}, capacity remains ${vecCapacity} (capacity does not shrink automatically)`);
    });
  }

  const btnVecReset = document.getElementById('vecBtnReset');
  if (btnVecReset) {
    btnVecReset.addEventListener('click', () => {
      vecItems = [];
      vecCapacity = 0;
      updateVecVisualizer("Vector reset to empty state.");
    });
  }

  updateVecVisualizer();


  // ==========================================================================
  // MODULE 3: STEP-BY-STEP BINARY SEARCH VISUALIZER (SECTION 4)
  // ==========================================================================
  const bsArray = [101, 102, 103, 104, 105, 107, 109, 112];
  let bsLeft = 0;
  let bsRight = bsArray.length - 1;
  let bsMid = -1;
  let bsTarget = 103;
  let bsStepIndex = 0;
  let bsFound = false;
  let bsFinished = false;
  let bsTimer = null;

  function renderBsTrack() {
    const track = document.getElementById('bsTrack');
    if (!track) return;
    track.innerHTML = '';

    bsArray.forEach((val, idx) => {
      const node = document.createElement('div');
      node.className = 'array-node';

      let badges = [];
      if (idx === bsLeft) badges.push('L');
      if (idx === bsRight) badges.push('R');
      if (idx === bsMid) badges.push('MID');

      const badgeStr = badges.length > 0 ? ` [${badges.join(',')}]` : '';

      node.innerHTML = `
        <span class="node-idx">[${idx}]${badgeStr}</span>
        <div class="node-id">#${val}</div>
        <div class="node-val">idx: ${idx}</div>
      `;

      if (bsFinished && bsFound && idx === bsMid) {
        node.classList.add('node-target-found');
      } else if (idx === bsMid) {
        node.classList.add('node-mid');
      } else if (idx >= bsLeft && idx <= bsRight) {
        node.classList.add('node-active');
      } else {
        node.classList.add('node-eliminated');
      }

      track.appendChild(node);
    });
  }

  function logBs(msg, type = 'info') {
    const logEl = document.getElementById('bsLog');
    if (!logEl) return;
    const time = new Date().toLocaleTimeString();
    let styledMsg = msg;
    if (type === 'success') styledMsg = `<span class="log-success">${msg}</span>`;
    else if (type === 'warn') styledMsg = `<span class="log-warn">${msg}</span>`;
    else if (type === 'highlight') styledMsg = `<span class="log-highlight">${msg}</span>`;
    logEl.innerHTML = `[${time}] ${styledMsg}<br>` + logEl.innerHTML;
  }

  function initBs() {
    if (bsTimer) clearInterval(bsTimer);
    const targetInput = document.getElementById('bsTargetInput');
    bsTarget = parseInt(targetInput.value, 10);
    if (isNaN(bsTarget)) {
      logBs("Please provide a valid numeric target ID.", "warn");
      return;
    }

    bsLeft = 0;
    bsRight = bsArray.length - 1;
    bsMid = -1;
    bsStepIndex = 0;
    bsFound = false;
    bsFinished = false;

    document.getElementById('bsBtnNext').disabled = false;
    document.getElementById('bsBtnAuto').disabled = false;
    document.getElementById('bsStateBadge').textContent = `Target: #${bsTarget} | Search Space: [0..${bsRight}]`;

    renderBsTrack();
    logBs(`Search initialized for Target #${bsTarget} in sorted array of size ${bsArray.length}. Window: [left=0, right=${bsRight}].`, "highlight");
  }

  function stepBs() {
    if (bsFinished) return;

    if (bsLeft > bsRight) {
      bsFinished = true;
      document.getElementById('bsBtnNext').disabled = true;
      document.getElementById('bsBtnAuto').disabled = true;
      if (bsTimer) clearInterval(bsTimer);
      document.getElementById('bsStateBadge').textContent = `NOT FOUND (left > right)`;
      logBs(`Search Terminated: left (${bsLeft}) > right (${bsRight}). Search space exhausted. Target #${bsTarget} NOT FOUND.`, "warn");
      renderBsTrack();
      return;
    }

    bsStepIndex++;
    bsMid = Math.floor(bsLeft + (bsRight - bsLeft) / 2);
    const midVal = bsArray[bsMid];

    renderBsTrack();

    if (midVal === bsTarget) {
      bsFound = true;
      bsFinished = true;
      document.getElementById('bsBtnNext').disabled = true;
      document.getElementById('bsBtnAuto').disabled = true;
      if (bsTimer) clearInterval(bsTimer);
      document.getElementById('bsStateBadge').textContent = `FOUND at index [${bsMid}]`;
      logBs(`Step ${bsStepIndex}: mid = ${bsLeft} + (${bsRight} - ${bsLeft})/2 = ${bsMid}. arr[${bsMid}] = #${midVal} == Target #${bsTarget}! MATCH FOUND IN O(log n).`, "success");
      renderBsTrack();
    } else if (midVal < bsTarget) {
      logBs(`Step ${bsStepIndex}: mid = ${bsMid} (#${midVal}). #${midVal} < Target #${bsTarget} &rarr; Target is in RIGHT half. Discarding left interval [${bsLeft}..${bsMid}]. Next left = ${bsMid + 1}.`, "highlight");
      bsLeft = bsMid + 1;
    } else {
      logBs(`Step ${bsStepIndex}: mid = ${bsMid} (#${midVal}). #${midVal} > Target #${bsTarget} &rarr; Target is in LEFT half. Discarding right interval [${bsMid}..${bsRight}]. Next right = ${bsMid - 1}.`, "highlight");
      bsRight = bsMid - 1;
    }
  }

  const btnBsStart = document.getElementById('bsBtnStart');
  if (btnBsStart) btnBsStart.addEventListener('click', initBs);

  const btnBsNext = document.getElementById('bsBtnNext');
  if (btnBsNext) btnBsNext.addEventListener('click', stepBs);

  const btnBsAuto = document.getElementById('bsBtnAuto');
  if (btnBsAuto) {
    btnBsAuto.addEventListener('click', () => {
      if (bsFinished) initBs();
      if (bsTimer) clearInterval(bsTimer);
      bsTimer = setInterval(() => {
        if (bsFinished) {
          clearInterval(bsTimer);
        } else {
          stepBs();
        }
      }, 900);
    });
  }

  const btnBsReset = document.getElementById('bsBtnReset');
  if (btnBsReset) {
    btnBsReset.addEventListener('click', () => {
      if (bsTimer) clearInterval(bsTimer);
      bsLeft = 0;
      bsRight = bsArray.length - 1;
      bsMid = -1;
      bsFinished = false;
      document.getElementById('bsBtnNext').disabled = true;
      document.getElementById('bsBtnAuto').disabled = true;
      document.getElementById('bsStateBadge').textContent = 'Ready to search';
      renderBsTrack();
      logBs("Binary search visualizer reset.");
    });
  }

  renderBsTrack();


  // ==========================================================================
  // MODULE 4: PREFIX SUM VISUALIZATION (SECTION 5)
  // ==========================================================================
  const psProducts = [
    { id: 101, qty: 25 },
    { id: 102, qty: 40 },
    { id: 103, qty: 12 },
    { id: 104, qty: 50 },
    { id: 105, qty: 8 }
  ];

  function renderPrefixTracks(highlightL = -1, highlightR = -1) {
    const prodTrack = document.getElementById('psProductTrack');
    const prefTrack = document.getElementById('psPrefixTrack');
    if (!prodTrack || !prefTrack) return;

    prodTrack.innerHTML = '';
    prefTrack.innerHTML = '';

    const prefixArray = [0];
    psProducts.forEach(p => {
      prefixArray.push(prefixArray[prefixArray.length - 1] + p.qty);
    });

    // Render Product Quantities
    psProducts.forEach((p, idx) => {
      const node = document.createElement('div');
      node.className = 'array-node';
      node.innerHTML = `
        <span class="node-idx">[${idx}]</span>
        <div class="node-id">#${p.id}</div>
        <div class="node-val">${p.qty} units</div>
      `;
      if (highlightL !== -1 && highlightR !== -1 && idx >= highlightL && idx <= highlightR) {
        node.classList.add('node-in-range');
      }
      prodTrack.appendChild(node);
    });

    // Render Prefix Array (N + 1 elements)
    prefixArray.forEach((val, idx) => {
      const node = document.createElement('div');
      node.className = 'array-node';

      let label = idx === 0 ? "prefix[0]=0" : `prefix[${idx}]`;
      node.innerHTML = `
        <span class="node-idx">${label}</span>
        <div class="node-id" style="color: var(--accent-purple);">${val}</div>
        <div class="node-val">${idx === 0 ? 'Base' : 'Sum(0..' + (idx-1) + ')'}</div>
      `;

      if (idx === highlightL) {
        node.style.borderColor = 'var(--accent-amber)';
        node.style.boxShadow = '0 0 10px rgba(245, 158, 11, 0.5)';
      }
      if (idx === highlightR + 1) {
        node.style.borderColor = 'var(--accent-cyan)';
        node.style.boxShadow = '0 0 10px rgba(56, 189, 248, 0.5)';
      }

      prefTrack.appendChild(node);
    });
  }

  function evaluatePrefixRange() {
    let startId = parseInt(document.getElementById('psStartInput').value, 10);
    let endId = parseInt(document.getElementById('psEndInput').value, 10);
    const logEl = document.getElementById('psLog');

    if (isNaN(startId) || isNaN(endId)) {
      if (logEl) logEl.innerHTML = "[!] Please enter valid start and end Product IDs.<br>" + logEl.innerHTML;
      return;
    }

    if (startId > endId) {
      [startId, endId] = [endId, startId];
      document.getElementById('psStartInput').value = startId;
      document.getElementById('psEndInput').value = endId;
    }

    let leftIdx = psProducts.findIndex(p => p.id >= startId);
    let rightIdx = -1;
    for (let i = psProducts.length - 1; i >= 0; i--) {
      if (psProducts[i].id <= endId) {
        rightIdx = i;
        break;
      }
    }

    const formulaEl = document.getElementById('psFormulaText');
    const resultBadge = document.getElementById('psResultBadge');

    if (leftIdx === -1 || rightIdx === -1 || leftIdx > rightIdx) {
      renderPrefixTracks(-1, -1);
      formulaEl.textContent = `RangeSum = 0 (No products match ID range [${startId}..${endId}])`;
      resultBadge.textContent = "Result: 0 units";
      if (logEl) logEl.innerHTML = `[${new Date().toLocaleTimeString()}] No products fall in range [${startId}..${endId}]. Result is 0 units.<br>` + logEl.innerHTML;
      return;
    }

    const prefixArray = [0];
    psProducts.forEach(p => prefixArray.push(prefixArray[prefixArray.length - 1] + p.qty));

    const prefixR = prefixArray[rightIdx + 1];
    const prefixL = prefixArray[leftIdx];
    const rangeSum = prefixR - prefixL;

    renderPrefixTracks(leftIdx, rightIdx);

    formulaEl.innerHTML = `RangeSum = prefix[${rightIdx + 1}] - prefix[${leftIdx}] = <strong>${prefixR} - ${prefixL} = ${rangeSum} units</strong>`;
    resultBadge.textContent = `Result: ${rangeSum} units`;

    if (logEl) {
      logEl.innerHTML = `[${new Date().toLocaleTimeString()}] Range [${startId}..${endId}]: Mapped indices [${leftIdx}..${rightIdx}]. Evaluated: prefix[${rightIdx + 1}] (${prefixR}) - prefix[${leftIdx}] (${prefixL}) = <span class="log-success">${rangeSum} units</span>.<br>` + logEl.innerHTML;
    }
  }

  const btnPsCompute = document.getElementById('psBtnCompute');
  if (btnPsCompute) btnPsCompute.addEventListener('click', evaluatePrefixRange);

  evaluatePrefixRange();


  // ==========================================================================
  // MODULE 5: ORDERED INSERTION VISUALIZER (SECTION 6)
  // ==========================================================================
  let oiArray = [101, 102, 104, 105, 108];

  function renderOiTrack(highlightIdx = -1) {
    const track = document.getElementById('oiTrack');
    if (!track) return;
    track.innerHTML = '';

    oiArray.forEach((id, idx) => {
      const node = document.createElement('div');
      node.className = 'array-node';
      node.innerHTML = `
        <span class="node-idx">[${idx}]</span>
        <div class="node-id">#${id}</div>
        <div class="node-val">item</div>
      `;
      if (idx === highlightIdx) {
        node.classList.add('node-target-found');
      }
      track.appendChild(node);
    });
  }

  const btnOiInsert = document.getElementById('oiBtnInsert');
  if (btnOiInsert) {
    btnOiInsert.addEventListener('click', () => {
      const newId = parseInt(document.getElementById('oiNewId').value, 10);
      const logEl = document.getElementById('oiLog');

      if (isNaN(newId) || newId <= 0) {
        if (logEl) logEl.innerHTML = "[!] Enter a valid positive Product ID.<br>" + logEl.innerHTML;
        return;
      }

      if (oiArray.includes(newId)) {
        if (logEl) logEl.innerHTML = `[!] Duplicate Product ID #${newId} already exists in sorted vector!<br>` + logEl.innerHTML;
        return;
      }

      // Find slot
      let insertIdx = oiArray.findIndex(x => x > newId);
      if (insertIdx === -1) insertIdx = oiArray.length;

      const shiftedCount = oiArray.length - insertIdx;
      oiArray.splice(insertIdx, 0, newId);
      renderOiTrack(insertIdx);

      if (logEl) {
        logEl.innerHTML = `[${new Date().toLocaleTimeString()}] <span class="log-success">Inserted #${newId} at index [${insertIdx}]</span>. Binary search located position in O(log n); ${shiftedCount} element(s) shifted right in O(n).<br>` + logEl.innerHTML;
      }
    });
  }

  const btnOiReset = document.getElementById('oiBtnReset');
  if (btnOiReset) {
    btnOiReset.addEventListener('click', () => {
      oiArray = [101, 102, 104, 105, 108];
      renderOiTrack();
      const logEl = document.getElementById('oiLog');
      if (logEl) logEl.innerHTML = `[${new Date().toLocaleTimeString()}] Ordered insertion array reset to default.<br>` + logEl.innerHTML;
    });
  }

  renderOiTrack();


  // ==========================================================================
  // MODULE 6: VIVA ACCORDION & CATEGORY FILTERING (SECTION 10)
  // ==========================================================================
  const accordionItems = document.querySelectorAll('.accordion-item');
  const filterBtns = document.querySelectorAll('.tab-btn');

  // Accordion Toggle Behavior
  accordionItems.forEach(item => {
    const header = item.querySelector('.accordion-header');
    if (header) {
      header.addEventListener('click', () => {
        const isActive = item.classList.contains('active');
        item.classList.toggle('active', !isActive);
      });
    }
  });

  // Filter Tabs
  filterBtns.forEach(btn => {
    btn.addEventListener('click', () => {
      filterBtns.forEach(b => b.classList.remove('active'));
      btn.classList.add('active');

      const filter = btn.getAttribute('data-filter');
      accordionItems.forEach(item => {
        const category = item.getAttribute('data-category');
        if (filter === 'all' || category === filter) {
          item.style.display = 'block';
        } else {
          item.style.display = 'none';
        }
      });
    });
  });

});
