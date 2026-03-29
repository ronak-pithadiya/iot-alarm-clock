const firebaseConfig = {
    apiKey: "FIREBASE_DB_API_KEY",
    authDomain: "FIREBASE_PROJECT_DOMAIN",
    databaseURL: "FIREBASE_DB_URL",
    projectId: "FIREBASE_PROJECT_id",
};

firebase.initializeApp(firebaseConfig);

const db = firebase.database();

const deviceRef = db.ref("device");
const alarmsRef = db.ref("alarms");
const runtimeRef = db.ref("runtime");
const historyRef = db.ref("history");