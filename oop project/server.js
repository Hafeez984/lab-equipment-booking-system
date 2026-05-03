const express = require('express');
const cors = require('cors');
const bodyParser = require('body-parser');
const fs = require('fs');
const path = require('path');

const app = express();
const PORT = 3000;
const DB_FILE = path.join(__dirname, 'data', 'db.json');

app.use(cors());
app.use(bodyParser.json());
app.use(express.static(path.join(__dirname))); // Serve frontend files

// --- Helper Functions ---
function getDb() {
    return JSON.parse(fs.readFileSync(DB_FILE, 'utf8'));
}

function saveDb(data) {
    fs.writeFileSync(DB_FILE, JSON.stringify(data, null, 2));
}

// --- APIs ---

// 1. Login (Simplified - ID Only)
app.post('/api/login', (req, res) => {
    const { id } = req.body;
    const db = getDb();

    // Logic: 1xxx = Student, 2xxx = Staff
    let role = null;
    let name = "Unknown User";

    if (id.startsWith('1')) {
        role = 'student';
        name = "Student User";
    } else if (id.startsWith('2')) {
        role = 'staff';
        name = "Staff Member";
    }

    // Check if user exists in DB for better name, but allow any ID for demo
    const existingUser = db.users.find(u => u.id === id);
    if (existingUser) {
        name = existingUser.name;
        role = existingUser.role;
    }

    if (role) {
        res.json({ success: true, user: { id, name, role } });
    } else {
        res.status(401).json({ success: false, message: "Invalid ID format. Use 1xxx for Student, 2xxx for Staff." });
    }
});

// 2. Get Equipment
app.get('/api/equipment', (req, res) => {
    const db = getDb();
    res.json(db.equipment);
});

// 3. Get Bookings
app.get('/api/bookings', (req, res) => {
    const db = getDb();
    res.json(db.bookings);
});

// 4. Create Booking
app.post('/api/bookings', (req, res) => {
    const db = getDb();
    const newBooking = {
        id: Date.now().toString(),
        ...req.body,
        status: "Pending",
        timestamp: new Date().toISOString()
    };
    db.bookings.push(newBooking);
    saveDb(db);
    res.json({ success: true, booking: newBooking });
});

// 5. Update Booking Status (Approve/Reject/Return)
app.patch('/api/bookings/:id', (req, res) => {
    const { id } = req.params;
    const { status } = req.body;
    const db = getDb();

    const bookingIndex = db.bookings.findIndex(b => b.id === id);
    if (bookingIndex === -1) return res.status(404).json({ error: "Booking not found" });

    db.bookings[bookingIndex].status = status;

    // Optional: Auto-update equipment status
    if (status === 'Approved') {
        const eqIndex = db.equipment.findIndex(e => e.id === db.bookings[bookingIndex].equipmentId);
        if (eqIndex > -1) db.equipment[eqIndex].status = 'Booked';
    } else if (status === 'Returned' || status === 'Rejected') {
        const eqIndex = db.equipment.findIndex(e => e.id === db.bookings[bookingIndex].equipmentId);
        if (eqIndex > -1) db.equipment[eqIndex].status = 'Available'; // Make available again
    }

    saveDb(db);
    res.json({ success: true });
});

// Serve Pages
app.get('/', (req, res) => {
    res.sendFile(path.join(__dirname, 'index.html'));
});

app.get('/login', (req, res) => {
    res.sendFile(path.join(__dirname, 'login.html'));
});

app.get('/dashboard', (req, res) => {
    res.sendFile(path.join(__dirname, 'dashboard.html'));
});


app.listen(PORT, () => {
    console.log(`Server running at http://localhost:${PORT}`);
    console.log(`- Student Login ID: 1001`);
    console.log(`- Staff Login ID: 2001`);
});
