import { db } from "./firebase.js";

import {
    ref,
    set,
    onValue
} from "https://www.gstatic.com/firebasejs/10.14.1/firebase-database.js";

const statusText = document.getElementById("status");
const alertBox = document.getElementById("alertBox");

const emergencyRef = ref(db, "emergencies/latest");

// Listen for Firebase updates
onValue(emergencyRef, (snapshot) => {

    const data = snapshot.val();

    if (data) {
        statusText.innerText = "EMERGENCY! Help Required!";
        statusText.style.color = "red";

        alertBox.style.borderLeft = "6px solid red";

        document.getElementById("latitude").innerText = data.latitude;
        document.getElementById("longitude").innerText = data.longitude;
        document.getElementById("time").innerText = data.time;

        const mapLink = document.getElementById("mapLink");

        mapLink.href =
            `https://www.google.com/maps?q=${data.latitude},${data.longitude}`;

        mapLink.style.display = "inline-block";
    }
});

// Send test emergency to Firebase
document.getElementById("testButton").addEventListener("click", async () => {

    const emergencyData = {
        status: "EMERGENCY",
        latitude: 17.3850,
        longitude: 78.4867,
        time: new Date().toLocaleString()
    };

    try {
        await set(emergencyRef, emergencyData);
        console.log("Emergency successfully sent to Firebase!");
    }
    catch (error) {
        console.error("Firebase error:", error);
        alert("Could not send emergency: " + error.message);
    }
});
