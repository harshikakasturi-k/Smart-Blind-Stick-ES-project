import { db } from "./firebase.js";

import {
    ref,
    set
} from "https://www.gstatic.com/firebasejs/10.14.1/firebase-database.js";

const SERVICE_UUID = "12345678-1234-1234-1234-123456789abc";
const CHARACTERISTIC_UUID = "abcd1234-1234-1234-1234-123456789abc";

const bleStatus = document.getElementById("bleStatus");
const gpsStatus = document.getElementById("gpsStatus");

let device;

document.getElementById("connectButton").addEventListener("click", async () => {

    try {
        bleStatus.innerText = "Searching for Smart Blind Stick...";

        device = await navigator.bluetooth.requestDevice({
            filters: [{ services: [SERVICE_UUID] }]
        });

        const server = await device.gatt.connect();

        const service = await server.getPrimaryService(SERVICE_UUID);

        const characteristic = await service.getCharacteristic(
            CHARACTERISTIC_UUID
        );

        await characteristic.startNotifications();

        characteristic.addEventListener(
            "characteristicvaluechanged",
            handleEmergency
        );

        bleStatus.innerText = "Connected to Smart Blind Stick!";

    } catch (error) {
        bleStatus.innerText = "Connection failed: " + error.message;
        console.error(error);
    }
});

async function handleEmergency(event) {

    const decoder = new TextDecoder();

    const message = decoder.decode(event.target.value);

    if (message.trim() === "EMERGENCY") {

        gpsStatus.innerText = "Emergency received! Getting location...";

        navigator.geolocation.getCurrentPosition(
            async (position) => {

                const latitude = position.coords.latitude;
                const longitude = position.coords.longitude;

                const emergencyData = {
                    status: "EMERGENCY",
                    latitude: latitude,
                    longitude: longitude,
                    time: new Date().toLocaleString()
                };

                try {
                    await set(
                        ref(db, "emergencies/latest"),
                        emergencyData
                    );

                    gpsStatus.innerText =
                        "Emergency location sent successfully!";

                } catch (error) {
                    gpsStatus.innerText = "Firebase upload failed!";
                    console.error(error);
                }
            },

            (error) => {
                gpsStatus.innerText = "Could not get GPS location: " + error.message;
            },

            {
                enableHighAccuracy: true,
                timeout: 20000
            }
        );
    }
}
