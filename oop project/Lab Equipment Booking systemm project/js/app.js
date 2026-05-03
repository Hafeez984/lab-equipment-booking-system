/**
 * Lab Booking System - Client Side Logic (Offline Mode)
 * Ported from C++ Logic for direct browser usage.
 */

// --- C++ Logic Ported to JS Constants ---
const STORAGE_KEYS = {
    USERS: 'lab_users',
    EQUIPMENT: 'lab_equipment',
    BOOKINGS: 'lab_bookings',
    CURRENT_USER: 'lab_current_user'
};

// --- Mock Data Initialization (Like the C++ initializeEquipment function) ---
function initData() {
    // Only initialize if not present to preserve state
    // Force re-initialization of equipment data to apply new images
    localStorage.removeItem(STORAGE_KEYS.EQUIPMENT);
    if (!localStorage.getItem(STORAGE_KEYS.EQUIPMENT)) {
        const equipment = [
            { id: '1', name: 'Oscilloscope', category: 'Electronics', status: 'Available', image: 'images/oscilloscope_1772276212097.png' },
            { id: '2', name: 'Multimeter', category: 'Electronics', status: 'Available', image: 'images/multimeter_1772276233511.png' },
            { id: '3', name: 'Power Supply', category: 'Electronics', status: 'Available', image: 'images/power_supply_1772276248713.png' },
            { id: '4', name: 'Function Gen.', category: 'Electronics', status: 'Available', image: 'images/function_generator_1772276262521.png' },
            { id: '5', name: 'Microscope', category: 'Biology', status: 'Available', image: 'images/microscope_1772276287001.png' },
            { id: '6', name: 'Centrifuge', category: 'Biology', status: 'Available', image: 'images/centrifuge_1772276302306.png' },
            { id: '7', name: 'Incubator', category: 'Biology', status: 'Available', image: 'images/incubator.jpg' },
            { id: '8', name: 'LCR Meter', category: 'Electronics', status: 'Available', image: 'images/lcr_meter.jpg' },
            { id: '9', name: 'pH Meter', category: 'Chemistry', status: 'Available', image: 'images/ph_meter.jpg' },
            { id: '10', name: 'Burette Set', category: 'Chemistry', status: 'Available', image: 'images/burette.jpg' },
            { id: '11', name: 'Laser Kit', category: 'Physics', status: 'Available', image: 'images/laser.jpg' },
            { id: '12', name: 'Soldering Station', category: 'Electronics', status: 'Available', image: 'images/soldering_station.jpg' }
        ];
        localStorage.setItem(STORAGE_KEYS.EQUIPMENT, JSON.stringify(equipment));
    }

    if (!localStorage.getItem(STORAGE_KEYS.USERS)) {
        // IDs from C++: 1xxx Student, 2xxx Staff
        const users = [
            { id: '1001', name: 'Student One', role: 'student' },
            { id: '2001', name: 'Dr. Staff', role: 'staff' }
        ];
        localStorage.setItem(STORAGE_KEYS.USERS, JSON.stringify(users));
    }

    if (!localStorage.getItem(STORAGE_KEYS.BOOKINGS)) {
        localStorage.setItem(STORAGE_KEYS.BOOKINGS, JSON.stringify([]));
    }
}

// --- Navigation & Auth ---
const currentUser = JSON.parse(sessionStorage.getItem(STORAGE_KEYS.CURRENT_USER));

// Check if we are on Login Page
if (document.getElementById('loginForm')) {
    initData(); // Ensure data exists

    document.getElementById('loginForm').addEventListener('submit', (e) => {
        e.preventDefault();
        const idInput = document.getElementById('idInput').value;
        const btn = e.target.querySelector('button');

        // Simulating C++ "User" Check
        let role = null;
        let name = "User";

        if (idInput.startsWith('1')) { role = 'student'; name = 'Student ' + idInput; }
        else if (idInput.startsWith('2')) { role = 'staff'; name = 'Staff ' + idInput; }

        if (role) {
            const userObj = { id: idInput, name: name, role: role };
            sessionStorage.setItem(STORAGE_KEYS.CURRENT_USER, JSON.stringify(userObj));
            window.location.href = 'dashboard.html';
        } else {
            const alert = document.getElementById('loginAlert');
            alert.innerText = "Invalid ID. Use 1xxx for Student, 2xxx for Staff.";
            alert.classList.remove('d-none');
        }
    });

    if (currentUser) window.location.href = 'dashboard.html';
}

// Check if we are on Dashboard
if (document.getElementById('app-view')) {
    if (!currentUser) {
        window.location.href = 'login.html';
    } else {
        initData();
        initDashboard();
    }
}

// --- Dashboard Logic ---
function initDashboard() {
    // Header Info
    document.getElementById('userName').innerText = currentUser.name;
    document.getElementById('userRole').innerText = currentUser.role.toUpperCase();
    document.getElementById('currentDate').innerText = new Date().toLocaleDateString();

    // Logout
    document.getElementById('logoutBtn').addEventListener('click', () => {
        sessionStorage.removeItem(STORAGE_KEYS.CURRENT_USER);
        window.location.href = 'login.html';
    });

    // Sidebar Navigation
    const nav = document.getElementById('sidebar-nav');

    // Inject Reset Data Button (Debug Feature)
    const sidebarFooter = document.querySelector('.sidebar .mt-auto');
    if (sidebarFooter && !document.getElementById('resetBtn')) {
        const resetBtn = document.createElement('div');
        resetBtn.className = 'nav-item text-warning';
        resetBtn.id = 'resetBtn';
        resetBtn.innerHTML = '<i class="fas fa-trash-restore w-25"></i> Reset Data';
        resetBtn.onclick = resetData;
        sidebarFooter.prepend(resetBtn);
    }

    if (currentUser.role === 'student') {
        nav.innerHTML = `
            <div class="nav-item active" onclick="loadView('home')"><i class="fas fa-home"></i> Home</div>
            <div class="nav-item" onclick="loadView('browse')"><i class="fas fa-th-large"></i> Browse Equipment</div>
            <div class="nav-item" onclick="loadView('my-bookings')"><i class="fas fa-calendar-check"></i> My Bookings</div>
        `;
        loadView('home');
    } else {
        nav.innerHTML = `
            <div class="nav-item active" onclick="loadView('staff-overview')"><i class="fas fa-chart-pie"></i> Overview</div>
            <div class="nav-item" onclick="loadView('approvals')"><i class="fas fa-clipboard-check"></i> Approvals</div>
        `;
        loadView('staff-overview');
    }

    // Active State Toggle
    document.querySelectorAll('.nav-item').forEach(el => {
        el.addEventListener('click', function () {
            if (this.id === 'logoutBtn' || this.id === 'resetBtn') return;
            document.querySelectorAll('.nav-item').forEach(n => n.classList.remove('active'));
            this.classList.add('active');
        });
    });
}

// --- View Router ---
function loadView(viewName) {
    const container = document.getElementById('app-view');
    const title = document.getElementById('pageTitle');

    // Get Data from LocalStorage (Sync)
    const equipment = JSON.parse(localStorage.getItem(STORAGE_KEYS.EQUIPMENT));
    const bookings = JSON.parse(localStorage.getItem(STORAGE_KEYS.BOOKINGS));

    if (viewName === 'home') {
        title.innerText = 'Welcome Back';
        renderStudentHome(container);
    } else if (viewName === 'browse') {
        title.innerText = 'Browse Equipment';
        renderEquipmentGrid(container, equipment, bookings);
    } else if (viewName === 'my-bookings') {
        title.innerText = 'My Bookings';
        renderMyBookings(container, bookings.filter(b => b.userId == currentUser.id));
    } else if (viewName === 'staff-overview') {
        title.innerText = 'Dashboard Overview';
        renderStaffStats(container, equipment, bookings);
    } else if (viewName === 'approvals') {
        title.innerText = 'Manage Approvals';
        renderApprovals(container, bookings);
    }
}

// --- Renderers ---
function renderEquipmentGrid(container, items, bookings) {
    container.innerHTML = `
        <div class="row g-4">
            ${items.map(item => {
        // Calculate dynamic status based on active bookings
        const activeBookings = bookings.filter(b =>
            b.equipmentId === item.id &&
            (b.status === 'Pending' || b.status === 'Approved')
        ).length;

        const limit = 5;
        const isAvailable = activeBookings < limit;
        const statusText = isAvailable ? 'Available' : 'Fully Booked';
        const statusClass = isAvailable ? 'available' : 'booked';

        // Check whether the 'image' field is a path or a font awesome icon class from an older cache.
        const isImagePath = item.image.includes('/') || item.image.includes('.');
        const imageHtml = isImagePath
            ? `<div class="eq-image bg-light overflow-hidden"><img src="${item.image}" alt="${item.name}" style="width: 100%; height: 100%; object-fit: cover;"></div>`
            : `<div class="eq-image"><i class="fas fa-${item.image}"></i></div>`;

        return `
                <div class="col-md-4">
                    <div class="eq-card h-100">
                        ${imageHtml}
                        <div class="eq-body">
                            <div class="d-flex justify-content-between align-items-start mb-2">
                                <h5 class="fw-bold mb-0">${item.name}</h5>
                                <span class="badge-status badge-${statusClass}">${statusText}</span>
                            </div>
                            <p class="text-muted small mb-3">${item.category}</p>
                            <div class="d-flex justify-content-between small text-muted mb-3">
                                <span>Availability:</span>
                                <span class="fw-bold ${isAvailable ? 'text-success' : 'text-danger'}">
                                    ${limit - activeBookings} / ${limit} left
                                </span>
                            </div>
                            <button class="btn btn-primary w-100"
                                onclick="openBookingModal('${item.id}', '${item.name}', '${item.image}')"
                                ${!isAvailable ? 'disabled' : ''}>
                                ${isAvailable ? 'Book Now' : 'Unavailable'}
                            </button>
                        </div>
                    </div>
                </div>
            `}).join('')}
        </div>
    `;
}

function renderMyBookings(container, bookings) {
    if (bookings.length === 0) {
        container.innerHTML = '<div class="alert alert-info">No bookings found.</div>';
        return;
    }
    container.innerHTML = `
        <div class="table-custom">
            <table class="table mb-0 align-middle">
                <thead>
                    <tr><th>Equipment</th><th>Date</th><th>Duration</th><th>Status</th><th>Action</th></tr>
                </thead>
                <tbody>
                    ${bookings.map(b => `
                        <tr>
                            <td class="fw-bold">${b.equipmentName}</td>
                            <td>${b.date}</td>
                            <td>${b.duration} hrs</td>
                            <td><span class="badge-status badge-${b.status.toLowerCase()}">${b.status}</span></td>
                            <td>${b.status === 'Approved' ? `<button class="btn btn-sm btn-outline-primary" onclick="updateStatus('${b.id}', 'Returned')">Return</button>` : '-'}</td>
                        </tr>
                    `).join('')}
                </tbody>
            </table>
        </div>
    `;
}

function renderStaffStats(container, equipment, bookings) {
    const total = equipment.length;
    const pending = bookings.filter(b => b.status === 'Pending').length;
    container.innerHTML = `
        <div class="row mb-4">
            <div class="col-6">
                <div class="stat-card">
                    <div>
                        <div class="stat-value text-primary">${total}</div>
                        <div class="stat-label">Total Equipment Types</div>
                    </div>
                    <i class="fas fa-cubes fa-2x text-muted"></i>
                </div>
            </div>
            <div class="col-6">
                <div class="stat-card">
                    <div>
                        <div class="stat-value text-warning">${pending}</div>
                        <div class="stat-label">Pending Requests</div>
                    </div>
                    <i class="fas fa-clock fa-2x text-muted"></i>
                </div>
            </div>
        </div>
    `;
}

function renderApprovals(container, bookings) {
    const pending = bookings.filter(b => b.status === 'Pending');
    if (pending.length === 0) {
        container.innerHTML = '<p class="text-muted">No pending requests.</p>';
        return;
    }
    container.innerHTML = `
        <div class="table-custom">
            <table class="table mb-0 align-middle">
                <thead><tr><th>Student</th><th>Equipment</th><th>Date</th><th>Actions</th></tr></thead>
                <tbody>
                    ${pending.map(b => `
                        <tr>
                            <td>${b.userName}<br><small>${b.userId}</small></td>
                            <td>${b.equipmentName}</td>
                            <td>${b.date}</td>
                            <td>
                                <button class="btn btn-sm btn-success" onclick="updateStatus('${b.id}', 'Approved')"><i class="fas fa-check"></i></button>
                                <button class="btn btn-sm btn-danger" onclick="updateStatus('${b.id}', 'Rejected')"><i class="fas fa-times"></i></button>
                            </td>
                        </tr>
                    `).join('')}
                </tbody>
            </table>
        </div>
    `;
}

// --- Action Handlers ---
window.openBookingModal = (id, name, imageUrl) => {
    document.getElementById('bookingEquipmentId').value = id;
    document.getElementById('bookingEquipmentName').innerText = name;
    const imgEl = document.getElementById('bookingEquipmentImage');
    if (imgEl) {
        if (imageUrl.includes('/') || imageUrl.includes('.')) {
            imgEl.innerHTML = `<img src="${imageUrl}" alt="${name}" style="width: 100%; height: 100%; object-fit: cover; border-radius: inherit;">`;
            imgEl.style.backgroundImage = 'none';
        } else {
            imgEl.innerHTML = `<i class="fas fa-${imageUrl} text-primary fa-lg d-flex align-items-center justify-content-center w-100 h-100"></i>`;
            imgEl.style.backgroundImage = 'none';
        }
    }
    new bootstrap.Modal(document.getElementById('bookingModal')).show();
};

document.getElementById('bookingForm')?.addEventListener('submit', (e) => {
    e.preventDefault();
    const bookings = JSON.parse(localStorage.getItem(STORAGE_KEYS.BOOKINGS));

    // Safety check again before submitting
    const equipmentId = document.getElementById('bookingEquipmentId').value;
    const activeCount = bookings.filter(b =>
        b.equipmentId === equipmentId &&
        (b.status === 'Pending' || b.status === 'Approved')
    ).length;

    if (activeCount >= 5) {
        alert("This equipment is fully booked!");
        return;
    }

    const newBooking = {
        id: Date.now().toString(),
        userId: currentUser.id,
        userName: currentUser.name,
        equipmentId: equipmentId,
        equipmentName: document.getElementById('bookingEquipmentName').innerText,
        date: document.getElementById('bookingDate').value,
        duration: document.getElementById('bookingDuration').value,
        status: 'Pending'
    };

    bookings.push(newBooking);
    localStorage.setItem(STORAGE_KEYS.BOOKINGS, JSON.stringify(bookings));

    bootstrap.Modal.getInstance(document.getElementById('bookingModal')).hide();
    alert("Booking Submitted!");
    loadView('my-bookings');
});

window.updateStatus = (id, status) => {
    const bookings = JSON.parse(localStorage.getItem(STORAGE_KEYS.BOOKINGS));
    const idx = bookings.findIndex(b => b.id === id);
    if (idx > -1) {
        bookings[idx].status = status;

        // Note: We no longer update the Equipment object status directly
        // because it is now calculated dynamically in renderEquipmentGrid based on count.

        localStorage.setItem(STORAGE_KEYS.BOOKINGS, JSON.stringify(bookings));

        // Refresh
        const view = document.querySelector('.nav-item.active').innerText.includes('Approvals') ? 'approvals' : 'my-bookings';
        loadView(view);
    }
};

function renderStudentHome(container) {
    const bookings = JSON.parse(localStorage.getItem(STORAGE_KEYS.BOOKINGS));
    // Filter for active bookings (Pending or Approved)
    const myActive = bookings.filter(b => b.userId == currentUser.id && (b.status === 'Pending' || b.status === 'Approved')).length;

    container.innerHTML = `
        <div class="row g-4">
            <div class="col-md-12">
                <div class="card border-0 shadow-sm p-4 bg-primary text-white" style="background: linear-gradient(45deg, #0d6efd, #0dcaf0);">
                    <h2 class="fw-bold">Welcome to IIUI Lab Portal</h2>
                    <p class="mb-4">Efficiently manage your lab equipment bookings and research schedule.</p>
                    <button class="btn btn-light text-primary fw-bold" onclick="loadView('browse'); document.querySelectorAll('.nav-item').forEach(n => n.classList.remove('active')); document.querySelectorAll('.nav-item')[1].classList.add('active');">
                        <i class="fas fa-plus-circle me-2"></i>New Booking
                    </button>
                </div>
            </div>
            
            <div class="col-md-6">
                <div class="stat-card">
                    <div>
                        <div class="stat-value text-primary">${myActive}</div>
                        <div class="stat-label">Your Active Bookings</div>
                    </div>
                    <i class="fas fa-flask fa-2x text-muted"></i>
                </div>
            </div>

            <div class="col-md-6">
                <div class="stat-card">
                    <div>
                        <div class="stat-value text-success">Online</div>
                        <div class="stat-label">System Status</div>
                    </div>
                    <i class="fas fa-wifi fa-2x text-muted"></i>
                </div>
            </div>
        </div>
    `;
}

// --- Reset Data Function ---
window.resetData = () => {
    if (confirm('Are you sure you want to reset all data? This will clear all bookings and restore default equipment/users.')) {
        localStorage.clear();
        sessionStorage.clear();
        location.reload();
    }
};
