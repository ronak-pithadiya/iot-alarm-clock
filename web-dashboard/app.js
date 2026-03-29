let alarms = [];
let history = [];

// DOM
const deviceTime = document.getElementById("deviceTime");
const deviceStatus = document.getElementById("deviceStatus");
const currentAlarmStatus = document.getElementById("currentAlarmStatus");
const snoozeControls = document.getElementById("snoozeControls");

const alarmsList = document.getElementById("alarmsList");
const historyList = document.getElementById("historyList");

const alarmCount = document.getElementById("alarmCount");

const addAlarmBtn = document.getElementById("addAlarmBtn");
const stopAlarmBtn = document.getElementById("stopAlarmBtn");
const clearHistoryBtn = document.getElementById("clearHistoryBtn");

document.addEventListener("DOMContentLoaded", () => {
  initFirebase();

  addAlarmBtn.addEventListener("click", addNewAlarm);
  stopAlarmBtn.addEventListener("click", stopAlarm);
  clearHistoryBtn.addEventListener("click", clearHistory);

  document.querySelectorAll("[data-snooze]").forEach((btn) => {
    btn.addEventListener("click", () => {
      snoozeAlarm(parseInt(btn.dataset.snooze));
    });
  });
});

function initFirebase() {
  /* DEVICE STATUS */

  deviceRef.on("value", (snap) => {
    const data = snap.val();

    if (!data) return;

    deviceTime.innerText = data.time;

    if (data.online) {
      deviceStatus.className = "status-badge status-online";
      deviceStatus.innerHTML =
        '<span class="status-dot"></span><span class="status-text">Online</span>';
    } else {
      deviceStatus.className = "status-badge status-offline";
      deviceStatus.innerHTML =
        '<span class="status-dot"></span><span class="status-text">Offline</span>';
    }
  });

  /* ALARMS */

  alarmsRef.on("value", (snap) => {
    const data = snap.val();

    if (!data) {
      alarms = [];
      renderAlarms();
      return;
    }

    alarms = Object.keys(data).map((id) => ({
      id,
      ...data[id],
    }));

    renderAlarms();
  });

  /* RUNTIME */

  runtimeRef.on("value", (snap) => {
    const data = snap.val();

    if (!data) return;

    if (data.triggered) {
      currentAlarmStatus.innerHTML =
        '<span class="status-icon">🔔</span><span>Alarm Ringing</span>';

      currentAlarmStatus.classList.add("ringing");
      snoozeControls.classList.remove("hidden");

      playAlarmSound();
    } else {
      currentAlarmStatus.innerHTML =
        '<span class="status-icon">💤</span><span>All Quiet</span>';

      currentAlarmStatus.classList.remove("ringing");
      snoozeControls.classList.add("hidden");
    }
  });

  /* HISTORY */

  historyRef.limitToLast(20).on("value", (snap) => {
    const data = snap.val();

    if (!data) {
      history = [];
      renderHistory();
      return;
    }

    history = Object.keys(data)
      .map((id) => ({
        time: data[id].time,
        label: data[id].alarm,
        status: data[id].action,
      }))
      .reverse();

    renderHistory();
  });
}

/* ADD ALARM */

function addNewAlarm() {
  const timeInput = document.getElementById("newAlarmTime");
  const labelInput = document.getElementById("newAlarmLabel");

  if (!timeInput.value) {
    showToast("Select time", "error");
    return;
  }

  const [hour, minute] = timeInput.value.split(":").map(Number);

  let repeat = [0, 0, 0, 0, 0, 0, 0];

  document.querySelectorAll(".day-btn.active").forEach((btn) => {
    repeat[parseInt(btn.dataset.day)] = 1;
  });

  const newAlarm = {
    hour,
    minute,
    label: labelInput.value || "Alarm",
    enabled: true,
    repeat,
  };

  alarmsRef.push(newAlarm);

  showToast("Alarm Added");

  timeInput.value = "";
  labelInput.value = "";

  resetDaySelector();
}

/* STOP ALARM */

function stopAlarm() {
  runtimeRef.update({
    triggered: false,
  });

  stopAlarmSound();

  showToast("Alarm stopped");
}

/* SNOOZE */

function snoozeAlarm(minutes) {
  const now = new Date();

  now.setMinutes(now.getMinutes() + minutes);

  const snoozeTime =
    String(now.getHours()).padStart(2, "0") +
    ":" +
    String(now.getMinutes()).padStart(2, "0");

  runtimeRef.update({
    snooze_until: snoozeTime,
  });

  stopAlarmSound();

  showToast("Snoozed " + minutes + " minutes");
}

/* DELETE ALARM */

function deleteAlarm(id) {
  if (!confirm("Delete alarm?")) return;

  alarmsRef.child(id).remove();
}

/* TOGGLE ALARM */

function toggleAlarm(id, enabled) {
  alarmsRef.child(id).update({
    enabled,
  });
}

/* CLEAR HISTORY */

function clearHistory() {
  historyRef.remove();

  showToast("History cleared");

  renderHistory();
}

// ================= RENDER FUNCTIONS =================

function renderAlarms() {

    if (!alarmsList) return;

    alarmCount.textContent = alarms.length;

    if (alarms.length === 0) {
        alarmsList.innerHTML = `<div class="empty-state"><p>No alarms</p></div>`;
        return;
    }

    alarmsList.innerHTML = "";

    alarms.forEach(alarm => {

        const card = createAlarmCard({
            id: alarm.id,
            hour: alarm.hour,
            minute: alarm.minute,
            label: alarm.label,
            enabled: alarm.enabled,
            days: alarm.repeat
                ? alarm.repeat.map((v,i)=> v ? i : null).filter(v=>v!==null)
                : []
        });

        const toggle = card.querySelector('input');
        toggle.addEventListener('change', e => {
            toggleAlarm(alarm.id, e.target.checked);
        });

        const del = card.querySelector('.alarm-delete');
        del.addEventListener('click', () => {
            deleteAlarm(alarm.id);
        });

        alarmsList.appendChild(card);
    });
}


function renderHistory(){

    if (!historyList) return;

    if(history.length === 0){
        historyList.innerHTML = `<div class="empty-state"><p>No history</p></div>`;
        return;
    }

    historyList.innerHTML = "";

    history.forEach(item=>{
        const el = createHistoryItem(item);
        historyList.appendChild(el);
    });
}