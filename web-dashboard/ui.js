// Toast notification function
function showToast(message, type = "success") {
  const toast = document.getElementById("toast");
  const toastMessage = document.getElementById("toastMessage");
  const toastIcon = toast.querySelector("i");

  toastMessage.innerText = message;

  // Update icon and style based on type
  if (type === "error") {
    toast.classList.add("error");
    toastIcon.className = "bi bi-x-circle-fill";
  } else {
    toast.classList.remove("error");
    toastIcon.className = "bi bi-check-circle-fill";
  }

  toast.classList.add("show");

  setTimeout(() => {
    toast.classList.remove("show");
  }, 3000);
}

// Tab navigation
function initTabs() {
  const tabButtons = document.querySelectorAll(".tab-btn");
  const tabContents = document.querySelectorAll(".tab-content");

  tabButtons.forEach((button) => {
    button.addEventListener("click", () => {
      const tabName = button.dataset.tab;

      // Remove active class from all tabs
      tabButtons.forEach((btn) => btn.classList.remove("active"));
      tabContents.forEach((content) => content.classList.remove("active"));

      // Add active class to clicked tab
      button.classList.add("active");
      document
        .querySelector(`[data-content="${tabName}"]`)
        .classList.add("active");
    });
  });
}

// Theme toggle
function initTheme() {
  const themeToggle = document.getElementById("themeToggle");
  const html = document.documentElement;
  const icon = themeToggle.querySelector("i");

  // Load saved theme
  const savedTheme = localStorage.getItem("theme") || "dark";
  html.setAttribute("data-theme", savedTheme);
  updateThemeIcon(icon, savedTheme);

  themeToggle.addEventListener("click", () => {
    const currentTheme = html.getAttribute("data-theme");
    const newTheme = currentTheme === "dark" ? "light" : "dark";

    html.setAttribute("data-theme", newTheme);
    localStorage.setItem("theme", newTheme);
    updateThemeIcon(icon, newTheme);

    showToast(`${newTheme === "dark" ? "Dark" : "Light"} mode enabled`);
  });
}

function updateThemeIcon(icon, theme) {
  icon.className =
    theme === "dark" ? "bi bi-moon-stars-fill" : "bi bi-sun-fill";
}

// Day selector
function initDaySelector() {
  const dayButtons = document.querySelectorAll(".day-btn");

  dayButtons.forEach((button) => {
    button.addEventListener("click", () => {
      button.classList.toggle("active");
    });
  });
}

function getSelectedDays() {
  const activeDays = document.querySelectorAll(".day-btn.active");
  return Array.from(activeDays).map((btn) => parseInt(btn.dataset.day));
}

function resetDaySelector() {
  document
    .querySelectorAll(".day-btn")
    .forEach((btn) => btn.classList.remove("active"));
}

// Render alarm card
function createAlarmCard(alarm) {
  const card = document.createElement("div");
  card.className = "alarm-card";
  card.dataset.alarmId = alarm.id;

  const timeStr = `${String(alarm.hour).padStart(2, "0")}:${String(alarm.minute).padStart(2, "0")}`;
  const days = ["S", "M", "T", "W", "T", "F", "S"];

  let daysHtml = "";
  if (alarm.days && alarm.days.length > 0) {
    daysHtml = '<div class="alarm-days">';
    days.forEach((day, index) => {
      const isActive = alarm.days.includes(index);
      daysHtml += `<span class="alarm-day ${isActive ? "active" : ""}">${day}</span>`;
    });
    daysHtml += "</div>";
  }

  card.innerHTML = `
        <label class="alarm-toggle">
            <input type="checkbox" ${alarm.enabled ? "checked" : ""} data-testid="alarm-toggle-${alarm.id}">
            <span class="alarm-toggle-slider"></span>
        </label>
        <div class="alarm-info">
            <div class="alarm-time">${timeStr}</div>
            <div class="alarm-label">${alarm.label || "Alarm"}</div>
            ${daysHtml}
        </div>
        <button class="alarm-delete" data-testid="alarm-delete-${alarm.id}">
            <i class="bi bi-trash"></i>
        </button>
    `;

  return card;
}

// Render history item
function createHistoryItem(item) {
  const historyItem = document.createElement("div");
  historyItem.className = "history-item";

  const icon =
    item.status === "triggered"
      ? "bi-bell-fill"
      : item.status === "stopped"
        ? "bi-stop-circle-fill"
        : "bi-alarm-fill";

  historyItem.innerHTML = `
        <div class="history-icon">
            <i class="bi ${icon}"></i>
        </div>
        <div class="history-content">
            <div class="history-label">${item.label}</div>
            <div class="history-time">${item.time}</div>
        </div>
        <span class="history-status ${item.status}">
            ${item.status.charAt(0).toUpperCase() + item.status.slice(1)}
            ${item.snoozeMinutes ? ` (${item.snoozeMinutes}m)` : ""}
        </span>
    `;

  return historyItem;
}

// Browser notification
function requestNotificationPermission() {
  if (!("Notification" in window)) {
    showToast("Browser does not support notifications", "error");
    return;
  }

  Notification.requestPermission().then((permission) => {
    updateNotificationStatus(permission);
    if (permission === "granted") {
      showToast("Notifications enabled!");
    } else {
      showToast("Notifications denied", "error");
    }
  });
}

function updateNotificationStatus(permission) {
  const statusEl = document.getElementById("notificationStatus");
  const btnEl = document.getElementById("enableNotificationsBtn");

  if (permission === "granted") {
    statusEl.className = "notification-status granted";
    statusEl.innerHTML =
      '<i class="bi bi-check-circle"></i><span>Notifications enabled</span>';
    btnEl.disabled = true;
    btnEl.innerHTML = '<i class="bi bi-check"></i>Enabled';
  } else if (permission === "denied") {
    statusEl.className = "notification-status denied";
    statusEl.innerHTML =
      '<i class="bi bi-x-circle"></i><span>Notifications blocked - please enable in browser settings</span>';
    btnEl.disabled = true;
  }
}

function showNotification(title, body) {
  if ("Notification" in window && Notification.permission === "granted") {
    new Notification(title, {
      body: body,
      icon: 'data:image/svg+xml,<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 100 100"><text y=".9em" font-size="90">⏰</text></svg>',
      badge:
        'data:image/svg+xml,<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 100 100"><text y=".9em" font-size="90">⏰</text></svg>',
      requireInteraction: true,
    });
  }
}

// Initialize UI
document.addEventListener("DOMContentLoaded", () => {
  initTabs();
  initTheme();
  initDaySelector();
});
