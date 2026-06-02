// Configuration
const USE_SERVER = window.location.protocol.includes('http');
const API_BASE = USE_SERVER ? '/api' : null;

// Tab switching
function showTab(tabName) {
    document.querySelectorAll('.tab-content').forEach(tab => tab.classList.remove('active'));
    document.querySelectorAll('.tab-btn').forEach(btn => btn.classList.remove('active'));
    document.getElementById(tabName).classList.add('active');
    event.target.classList.add('active');
    refreshData();
}

// Show notification toast
function showToast(message, type = 'success') {
    const toast = document.getElementById('toast');
    toast.textContent = message;
    toast.className = `toast show ${type}`;
    setTimeout(() => toast.classList.remove('show'), 3000);
}

// Load JSON data - FIXED VERSION
async function loadJSON(filename) {
    try {
        let response;
        
        if (USE_SERVER) {
            // Try server API first
            response = await fetch(`${API_BASE}/read?file=${filename}`);
        } else {
            // Fallback to direct file access
            response = await fetch(`../data/${filename}`);
        }
        
        if (!response.ok) {
            console.log(`Could not load ${filename}, status: ${response.status}`);
            return getEmptyStructure(filename);
        }
        
        const data = await response.json();
        console.log(`✓ Loaded ${filename}:`, data);
        return data;
        
    } catch (error) {
        console.error(`Error loading ${filename}:`, error);
        return getEmptyStructure(filename);
    }
}

// Get empty structure based on filename
function getEmptyStructure(filename) {
    if (filename.includes('stock')) return { medicines: [] };
    if (filename.includes('prescription')) return { prescriptions: [] };
    if (filename.includes('transaction')) return { transactions: [] };
    if (filename.includes('graph')) return { rooms: [], connections: [] };
    return {};
}

// Save JSON data
async function saveJSON(filename, data) {
    try {
        if (!USE_SERVER) {
            showToast('Server not running. Please start server to save data.', 'error');
            console.error('Cannot save without server');
            return false;
        }
        
        const response = await fetch(`${API_BASE}/write`, {
            method: 'POST',
            headers: {
                'Content-Type': 'application/json'
            },
            body: JSON.stringify({
                filename: filename,
                content: data
            })
        });
        
        if (!response.ok) {
            throw new Error(`Server returned ${response.status}`);
        }
        
        const result = await response.json();
        console.log(`✓ Saved ${filename}`, result);
        return result.status === 'success';
        
    } catch (error) {
        console.error('Save error:', error);
        showToast('Failed to save data. Check if server is running.', 'error');
        return false;
    }
}

// ADD MEDICINE
async function addMedicine(event) {
    event.preventDefault();
    
    const batchId = document.getElementById('batch-id').value.trim();
    const medicineName = document.getElementById('medicine-name').value.trim();
    const quantity = parseInt(document.getElementById('quantity').value);
    const expiryDate = document.getElementById('expiry-date').value;
    
    if (!batchId || !medicineName || !quantity || !expiryDate) {
        showToast('Please fill all fields', 'error');
        return;
    }
    
    // Load existing stock
    let stockData = await loadJSON('stock.json');
    
    // Check if batch ID already exists
    const existing = stockData.medicines.find(m => m.batch_id === batchId);
    if (existing) {
        existing.quantity += quantity;
        showToast(`Updated ${medicineName} quantity to ${existing.quantity}`, 'success');
    } else {
        // Add new medicine
        stockData.medicines.push({
            batch_id: batchId,
            name: medicineName,
            quantity: quantity,
            expiry_date: expiryDate
        });
        showToast(`Added ${medicineName} successfully!`, 'success');
    }
    
    // Save to server
    const saved = await saveJSON('stock.json', stockData);
    
    if (saved) {
        // Also add transaction
        await addTransaction('ADD', medicineName, quantity);
        
        // Reset form
        document.getElementById('add-medicine-form').reset();
        
        // Refresh display
        setTimeout(async () => {
            await loadStockData();
            await updateDashboard();
        }, 500);
    }
}

// ADD PRESCRIPTION
async function addPrescription(event) {
    event.preventDefault();
    
    const patientName = document.getElementById('patient-name').value.trim();
    const medicine = document.getElementById('prx-medicine').value.trim();
    const quantity = parseInt(document.getElementById('prx-quantity').value);
    const priority = parseInt(document.getElementById('priority').value);
    
    if (!patientName || !medicine || !quantity) {
        showToast('Please fill all fields', 'error');
        return;
    }
    
    // Load existing prescriptions
    let prxData = await loadJSON('prescriptions.json');
    
    // Generate ID
    const id = 'PRX' + String(prxData.prescriptions.length + 1).padStart(4, '0');
    const timestamp = new Date().toISOString().replace('T', ' ').substring(0, 19);
    
    // Add prescription
    prxData.prescriptions.push({
        id: id,
        patient_name: patientName,
        medicine: medicine,
        quantity: quantity,
        priority: priority,
        timestamp: timestamp
    });
    
    // Save
    const saved = await saveJSON('prescriptions.json', prxData);
    
    if (saved) {
        const priorityText = priority === 1 ? 'Emergency' : priority === 2 ? 'Urgent' : 'Normal';
        showToast(`Added ${priorityText} prescription for ${patientName}`, 'success');
        
        // Reset form
        document.getElementById('add-prescription-form').reset();
        
        // Refresh
        setTimeout(async () => {
            await loadPrescriptionData();
            await updateDashboard();
        }, 500);
    }
}

// ADD ROOM
async function addRoom(event) {
    event.preventDefault();
    
    const roomName = document.getElementById('room-name').value.trim();
    
    if (!roomName) {
        showToast('Please enter room name', 'error');
        return;
    }
    
    // Load existing graph
    let graphData = await loadJSON('delivery_graph.json');
    
    // Check if room exists
    if (graphData.rooms.includes(roomName)) {
        showToast(`Room "${roomName}" already exists!`, 'error');
        return;
    }
    
    // Add room
    graphData.rooms.push(roomName);
    
    // Save
    const saved = await saveJSON('delivery_graph.json', graphData);
    
    if (saved) {
        showToast(`Added room: ${roomName}`, 'success');
        document.getElementById('add-room-form').reset();
        setTimeout(() => displayGraph(), 500);
    }
}

// ADD CONNECTION
async function addConnection(event) {
    event.preventDefault();
    
    const fromRoom = document.getElementById('from-room').value.trim();
    const toRoom = document.getElementById('to-room').value.trim();
    const distance = parseInt(document.getElementById('distance').value);
    
    if (!fromRoom || !toRoom || !distance) {
        showToast('Please fill all fields', 'error');
        return;
    }
    
    if (fromRoom === toRoom) {
        showToast('From and To rooms cannot be the same!', 'error');
        return;
    }
    
    // Load existing graph
    let graphData = await loadJSON('delivery_graph.json');
    
    // Add rooms if they don't exist
    if (!graphData.rooms.includes(fromRoom)) {
        graphData.rooms.push(fromRoom);
    }
    if (!graphData.rooms.includes(toRoom)) {
        graphData.rooms.push(toRoom);
    }
    
    // Check if connection already exists
    const exists = graphData.connections.some(c => 
        (c.from === fromRoom && c.to === toRoom) || 
        (c.from === toRoom && c.to === fromRoom)
    );
    
    if (exists) {
        showToast('Connection already exists!', 'error');
        return;
    }
    
    // Add connection
    graphData.connections.push({
        from: fromRoom,
        to: toRoom,
        weight: distance
    });
    
    // Save
    const saved = await saveJSON('delivery_graph.json', graphData);
    
    if (saved) {
        showToast(`Connected ${fromRoom} ↔ ${toRoom} (${distance} units)`, 'success');
        document.getElementById('add-connection-form').reset();
        setTimeout(() => displayGraph(), 500);
    }
}

// ADD TRANSACTION
async function addTransaction(type, medicine, quantity) {
    let txnData = await loadJSON('transactions.json');
    
    const id = 'TXN' + String(txnData.transactions.length + 1).padStart(4, '0');
    const timestamp = new Date().toISOString().replace('T', ' ').substring(0, 19);
    
    txnData.transactions.unshift({
        id: id,
        type: type,
        medicine: medicine,
        quantity: quantity,
        timestamp: timestamp
    });
    
    await saveJSON('transactions.json', txnData);
}

// FIND SHORTEST PATH
async function findShortestPath(event) {
    event.preventDefault();
    
    const fromRoom = document.getElementById('path-from').value.trim();
    const toRoom = document.getElementById('path-to').value.trim();
    
    if (!fromRoom || !toRoom) {
        showToast('Please enter both rooms', 'error');
        return;
    }
    
    const graphData = await loadJSON('delivery_graph.json');
    
    if (!graphData.rooms.includes(fromRoom)) {
        document.getElementById('path-result').innerHTML = 
            '<div class="error">❌ Start room not found in the graph!</div>';
        return;
    }
    
    if (!graphData.rooms.includes(toRoom)) {
        document.getElementById('path-result').innerHTML = 
            '<div class="error">❌ End room not found in the graph!</div>';
        return;
    }
    
    // Build adjacency list
    const graph = {};
    graphData.rooms.forEach(room => graph[room] = {});
    
    graphData.connections.forEach(conn => {
        graph[conn.from][conn.to] = conn.weight;
        graph[conn.to][conn.from] = conn.weight;
    });
    
    // Dijkstra's Algorithm
    const distances = {};
    const previous = {};
    const unvisited = new Set(graphData.rooms);
    
    graphData.rooms.forEach(room => {
        distances[room] = Infinity;
        previous[room] = null;
    });
    distances[fromRoom] = 0;
    
    while (unvisited.size > 0) {
        let current = null;
        let minDist = Infinity;
        
        for (let room of unvisited) {
            if (distances[room] < minDist) {
                minDist = distances[room];
                current = room;
            }
        }
        
        if (current === null || distances[current] === Infinity) break;
        
        unvisited.delete(current);
        
        if (current === toRoom) break;
        
        for (let neighbor in graph[current]) {
            if (unvisited.has(neighbor)) {
                const alt = distances[current] + graph[current][neighbor];
                if (alt < distances[neighbor]) {
                    distances[neighbor] = alt;
                    previous[neighbor] = current;
                }
            }
        }
    }
    
    // Build path
    const path = [];
    let current = toRoom;
    
    while (current !== null) {
        path.unshift(current);
        current = previous[current];
    }
    
    // Display result
    const resultDiv = document.getElementById('path-result');
    
    if (distances[toRoom] === Infinity || path[0] !== fromRoom) {
        resultDiv.innerHTML = `
            <div class="error">
                <h4>❌ No Path Found!</h4>
                <p>There is no connection between ${fromRoom} and ${toRoom}.</p>
            </div>
        `;
    } else {
        resultDiv.innerHTML = `
            <div class="success">
                <h4>✅ Shortest Path Found!</h4>
                <p><strong>Distance:</strong> ${distances[toRoom]} units</p>
                <p><strong>Route:</strong> ${path.join(' → ')}</p>
                <p><strong>Hops:</strong> ${path.length - 1}</p>
            </div>
        `;
    }
}

// LOAD STOCK DATA
async function loadStockData() {
    const data = await loadJSON('stock.json');
    const tbody = document.getElementById('stock-tbody');
    
    console.log('Loading stock data:', data);
    
    if (!data || !data.medicines || data.medicines.length === 0) {
        tbody.innerHTML = '<tr><td colspan="5" class="no-data">No medicines in stock. Add medicines using the form above or check if data files exist.</td></tr>';
        return;
    }
    
    tbody.innerHTML = '';
    
    data.medicines.forEach(med => {
        const row = document.createElement('tr');
        const daysLeft = getDaysUntilExpiry(med.expiry_date);
        let statusClass = 'status-ok';
        let statusText = '✅ Good';
        
        if (daysLeft < 0) {
            statusClass = 'status-danger';
            statusText = '❌ EXPIRED';
        } else if (daysLeft < 30) {
            statusClass = 'status-warning';
            statusText = `⚠️ ${daysLeft} days`;
        }
        
        row.innerHTML = `
            <td><strong>${med.batch_id}</strong></td>
            <td>${med.name}</td>
            <td>${med.quantity}</td>
            <td>${med.expiry_date}</td>
            <td><span class="status-badge ${statusClass}">${statusText}</span></td>
        `;
        tbody.appendChild(row);
    });
    
    console.log(`✓ Displayed ${data.medicines.length} medicines`);
}

// LOAD PRESCRIPTION DATA
async function loadPrescriptionData() {
    const data = await loadJSON('prescriptions.json');
    const emergencyTbody = document.getElementById('emergency-tbody');
    const normalTbody = document.getElementById('normal-tbody');
    
    console.log('Loading prescription data:', data);
    
    if (!data || !data.prescriptions || data.prescriptions.length === 0) {
        emergencyTbody.innerHTML = '<tr><td colspan="6" class="no-data">No emergency/urgent prescriptions</td></tr>';
        normalTbody.innerHTML = '<tr><td colspan="4" class="no-data">No normal prescriptions</td></tr>';
        return;
    }
    
    emergencyTbody.innerHTML = '';
    normalTbody.innerHTML = '';
    
    let hasEmergency = false;
    let hasNormal = false;
    
    data.prescriptions.sort((a, b) => a.priority - b.priority);
    
    data.prescriptions.forEach(prx => {
        const row = document.createElement('tr');
        
        if (prx.priority <= 2) {
            hasEmergency = true;
            const priorityClass = prx.priority === 1 ? 'priority-emergency' : 'priority-urgent';
            const priorityText = prx.priority === 1 ? '🚨 EMERGENCY' : '⚠️ URGENT';
            
            row.innerHTML = `
                <td><strong>${prx.id}</strong></td>
                <td>${prx.patient_name}</td>
                <td>${prx.medicine}</td>
                <td>${prx.quantity}</td>
                <td><span class="${priorityClass}">${priorityText}</span></td>
                <td>${prx.timestamp}</td>
            `;
            emergencyTbody.appendChild(row);
        } else {
            hasNormal = true;
            row.innerHTML = `
                <td><strong>${prx.id}</strong></td>
                <td>${prx.patient_name}</td>
                <td>${prx.medicine}</td>
                <td>${prx.quantity}</td>
            `;
            normalTbody.appendChild(row);
        }
    });
    
    if (!hasEmergency) {
        emergencyTbody.innerHTML = '<tr><td colspan="6" class="no-data">No emergency/urgent prescriptions</td></tr>';
    }
    if (!hasNormal) {
        normalTbody.innerHTML = '<tr><td colspan="4" class="no-data">No normal prescriptions</td></tr>';
    }
    
    console.log(`✓ Displayed ${data.prescriptions.length} prescriptions`);
}

// LOAD TRANSACTION DATA
async function loadTransactionData() {
    const data = await loadJSON('transactions.json');
    const tbody = document.getElementById('transactions-tbody');
    
    console.log('Loading transaction data:', data);
    
    if (!data || !data.transactions || data.transactions.length === 0) {
        tbody.innerHTML = '<tr><td colspan="5" class="no-data">No transactions recorded yet</td></tr>';
        return;
    }
    
    tbody.innerHTML = '';
    
    data.transactions.slice(0, 50).forEach(txn => {
        const row = document.createElement('tr');
        row.innerHTML = `
            <td><strong>${txn.id}</strong></td>
            <td><span class="type-badge type-${txn.type.toLowerCase()}">${txn.type}</span></td>
            <td>${txn.medicine}</td>
            <td>${txn.quantity}</td>
            <td>${txn.timestamp}</td>
        `;
        tbody.appendChild(row);
    });
    
    console.log(`✓ Displayed ${Math.min(50, data.transactions.length)} transactions`);
}

// DISPLAY GRAPH
async function displayGraph() {
    const data = await loadJSON('delivery_graph.json');
    const roomsList = document.getElementById('rooms-list');
    const connectionsList = document.getElementById('connections-list');
    
    console.log('Loading graph data:', data);
    
    if (!data || !data.rooms || data.rooms.length === 0) {
        roomsList.innerHTML = '<p class="no-data">No rooms added yet</p>';
        connectionsList.innerHTML = '<h4>Connections:</h4><p class="no-data">No connections added yet</p>';
        return;
    }
    
    roomsList.innerHTML = '<h4>Rooms (' + data.rooms.length + '):</h4>' + 
        data.rooms.map((room, i) => 
            `<div class="room-badge">${i + 1}. ${room}</div>`
        ).join('');
    
    if (data.connections && data.connections.length > 0) {
        connectionsList.innerHTML = '<h4>Connections (' + data.connections.length + '):</h4>' + 
            data.connections.map(conn => 
                `<div class="connection-item">
                    ${conn.from} ↔ ${conn.to} 
                    <span class="distance">${conn.weight} units</span>
                </div>`
            ).join('');
    } else {
        connectionsList.innerHTML = '<h4>Connections:</h4><p class="no-data">No connections added yet</p>';
    }
    
    console.log(`✓ Displayed ${data.rooms.length} rooms and ${data.connections?.length || 0} connections`);
}

// UPDATE DASHBOARD
async function updateDashboard() {
    const stockData = await loadJSON('stock.json');
    const prxData = await loadJSON('prescriptions.json');
    const txnData = await loadJSON('transactions.json');
    
    document.getElementById('total-medicines').textContent = 
        stockData && stockData.medicines ? stockData.medicines.length : 0;
    
    document.getElementById('pending-prescriptions').textContent = 
        prxData && prxData.prescriptions ? prxData.prescriptions.length : 0;
    
    const today = new Date().toISOString().split('T')[0];
    let todayCount = 0;
    if (txnData && txnData.transactions) {
        todayCount = txnData.transactions.filter(txn => txn.timestamp.startsWith(today)).length;
    }
    document.getElementById('today-transactions').textContent = todayCount;
    
    let expiringSoon = 0;
    if (stockData && stockData.medicines) {
        expiringSoon = stockData.medicines.filter(med => {
            const days = getDaysUntilExpiry(med.expiry_date);
            return days >= 0 && days < 30;
        }).length;
    }
    document.getElementById('expiring-soon').textContent = expiringSoon;
}

function getDaysUntilExpiry(expiryDate) {
    const expiry = new Date(expiryDate);
    const today = new Date();
    const diffTime = expiry - today;
    return Math.ceil(diffTime / (1000 * 60 * 60 * 24));
}

function searchStock() {
    const input = document.getElementById('search-stock').value.toLowerCase();
    const tbody = document.getElementById('stock-tbody');
    const rows = tbody.getElementsByTagName('tr');
    
    for (let i = 0; i < rows.length; i++) {
        const cells = rows[i].getElementsByTagName('td');
        let found = false;
        for (let j = 0; j < cells.length; j++) {
            if (cells[j].textContent.toLowerCase().includes(input)) {
                found = true;
                break;
            }
        }
        rows[i].style.display = found ? '' : 'none';
    }
}

async function refreshData() {
    console.log('🔄 Refreshing all data...');
    await Promise.all([
        loadStockData(),
        loadPrescriptionData(),
        loadTransactionData(),
        displayGraph(),
        updateDashboard()
    ]);
    console.log('✓ Refresh complete');
}

// Initial load
window.onload = () => {
    console.log('🚀 Initializing Pharmacy Dispenser System...');
    console.log('Server mode:', USE_SERVER ? 'YES' : 'NO (file:// protocol)');
    console.log('API Base:', API_BASE || 'Direct file access');
    
    refreshData();
    
    // Auto-refresh every 10 seconds
    setInterval(refreshData, 10000);
};