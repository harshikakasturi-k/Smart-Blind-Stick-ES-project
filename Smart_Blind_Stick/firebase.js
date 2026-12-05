import { initializeApp } from "https://www.gstatic.com/firebasejs/10.14.1/firebase-app.js";

import { getDatabase } from "https://www.gstatic.com/firebasejs/10.14.1/firebase-database.js";

// Your Firebase project configuration
const firebaseConfig = {
    apiKey: "AIzaSyC3NbTYtPi_cn2wRPcUqh7iHrF62JkiiT0",
    authDomain: "smart-blind-stick-ffc38.firebaseapp.com",
    databaseURL: "https://smart-blind-stick-ffc38-default-rtdb.asia-southeast1.firebasedatabase.app",
    projectId: "smart-blind-stick-ffc38",
    storageBucket: "smart-blind-stick-ffc38.firebasestorage.app",
    messagingSenderId: "813811712427",
    appId: "1:813811712427:web:96188a9e3a456c2c4bd2ee"
};

// Initialize Firebase
const app = initializeApp(firebaseConfig);

// Connect to Realtime Database
export const db = getDatabase(app);

console.log("Firebase connected successfully!");
