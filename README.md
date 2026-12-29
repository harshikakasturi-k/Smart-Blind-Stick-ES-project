# Smart Blind Stick

A Smart Blind Stick project using an ESP32, Bluetooth Low Energy (BLE), phone GPS, Firebase Realtime Database, and two web pages.

## VS Code project structure

```text
Smart_Blind_Stick/
├── caretaker.html       # Caretaker emergency dashboard
├── index.html           # Phone interface
├── style.css            # Shared styling
├── script.js            # Caretaker dashboard logic
├── sender.js            # Phone BLE + GPS + Firebase logic
└── SmartBlindStick.ino  # ESP32 Arduino firmware
```

## Run locally in VS Code

1. Extract the project ZIP.
2. Open the `Smart_Blind_Stick` folder in VS Code.
3. Install the **Live Server** extension.
4. Right-click `caretaker.html` and choose **Open with Live Server**.
5. Open `index.html` in a separate browser tab using Live Server.
6. Test the caretaker page using **Simulate Emergency**.

Do not open the HTML files by double-clicking them with a `file://` URL. Use Live Server or an HTTPS deployment.

## Deploy on Netlify

1. Sign in at https://www.netlify.com/.
2. Choose **Add new site** → **Deploy manually**.
3. Drag the extracted `Smart_Blind_Stick` folder (the folder containing `caretaker.html` and `index.html`) into the Netlify deploy area.
4. After deployment, open the Netlify site URL.
5. Phone page: `https://YOUR-SITE-NAME.netlify.app/index.html`
6. Caretaker dashboard: `https://YOUR-SITE-NAME.netlify.app/caretaker.html`

You can set `caretaker.html` as the site's root page by renaming it to `index.html`, but this would conflict with the phone page's current `index.html`. To keep both exact files, use the URLs above.

## Firebase setup required

The supplied `firebase.js` connects to the Firebase project configuration included in the code. In Firebase Console, check that Realtime Database exists and that your database rules permit the intended reads and writes. Do not leave a production database publicly readable/writable. Configure appropriate authentication and security rules before real-world use.

## Hardware / browser notes

- The firmware is written for an ESP32 using the Arduino ESP32 BLE libraries.
- The phone web page uses the Web Bluetooth API. Use a supported browser/device (typically Chrome on Android or desktop Chrome); iOS Safari does not support Web Bluetooth.
- Bluetooth and geolocation require a secure context such as HTTPS. Netlify provides HTTPS.
- Grant browser location permission on the phone.
- The phone must remain connected to the ESP32 and the page must be active to receive the SOS notification and upload the location with this implementation.

## Important testing note

The **Simulate Emergency** button writes a fixed sample location (17.3850, 78.4867) to Firebase. It is only a dashboard test, not the phone's live GPS location.

The supplied code is kept as provided. Test the complete hardware, BLE, GPS and Firebase flow before relying on it. This project is a prototype and is not a certified assistive or emergency-response device.
