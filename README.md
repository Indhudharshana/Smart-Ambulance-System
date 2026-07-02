# 🚑 Smart Ambulance System

## GPS-Based Smart Traffic Signal System for Ambulance Priority

![ESP32](https://img.shields.io/badge/ESP32-IoT-blue)
![MIT App Inventor](https://img.shields.io/badge/MIT%20App%20Inventor-Mobile%20App-green)
![Arduino](https://img.shields.io/badge/Arduino-IDE-teal)
![GPS](https://img.shields.io/badge/GPS-Live%20Tracking-orange)

---

## 📖 About the Project

Traffic congestion is one of the biggest challenges faced by ambulances during emergencies. Even a few minutes of delay at traffic intersections can significantly affect patient care.

This project presents a **GPS-based Smart Traffic Signal System** that gives ambulances priority at traffic signals. The ambulance's live location is tracked through a mobile application developed using **MIT App Inventor**. Based on the selected hospital and generated route, the system identifies upcoming traffic signals and communicates with an **ESP32** to turn the required signal green before the ambulance reaches the junction.

After the ambulance passes, the traffic signal automatically returns to its normal operation, allowing regular traffic to continue smoothly.

---

## ✨ Key Features

- 📍 Live GPS tracking of the ambulance
- 🏥 Hospital search and destination selection
- 🗺️ Route generation using Google Directions API
- 🚦 Automatic identification of traffic signals on the route
- 📡 Wireless communication between the mobile app and ESP32
- 💚 Automatic green signal for the ambulance
- 🔄 Automatic restoration of the normal traffic cycle
- 📱 Android application built with MIT App Inventor

---

## 🛠 Technologies Used

### Software

- MIT App Inventor
- Arduino IDE
- Google Directions API
- OpenStreetMap
- HTTP Communication

### Hardware

- ESP32 Microcontroller
- Android Smartphone
- Traffic Signal LEDs
- Power Supply

---

## ⚙️ System Workflow

```
Ambulance App
        │
        ▼
Live GPS Tracking
        │
        ▼
Google Directions API
        │
        ▼
Route & Signal Identification
        │
        ▼
HTTP Request
        │
        ▼
ESP32 Controller
        │
        ▼
Traffic Signal Control
```

---

## 🚀 How It Works

1. The ambulance application fetches the current GPS location.
2. The destination hospital is selected.
3. The shortest route is generated using Google Directions API.
4. Traffic signals along the selected route are identified.
5. When the ambulance comes within approximately **1 km** of a traffic signal, the application sends a command to the ESP32.
6. The ESP32 changes the corresponding traffic signal to **GREEN**, allowing the ambulance to pass without delay.
7. Once the ambulance crosses the junction, the traffic signal automatically switches back to its normal cycle.

---

## 📂 Project Structure

```
Smart-Ambulance-System/
│
├── ESP32/
│   └── traffic_code.ino
│
├── MIT_APP/
│   ├── LifeLane.aia
│   └── LifeLane.apk
│
├── docs/
│   └── Project Report.pdf
│
├── images/
│   ├── located_destination.png
│   ├── route_drawn.png
│   ├── signal_identified.png
│   ├── hardware_implementation.png
│
├── README.md
├── LICENSE
└── .gitignore
```

---

## 📷 Project Screenshots

### Destination Selection

![Destination](images/loacated%20the%20destination.png)

### Route Generation

![Route](images/route%20drawn.png)

### Traffic Signal Detection

![Signal](images/signal%20identified.png)

### Hardware Prototype

![Hardware](images/hardware%20implementation.png)

---

## 💡 Future Improvements

Some features that can be added in future versions include:

- AI-based route optimization
- Support for multiple ambulances
- Cloud-based monitoring dashboard
- Integration with smart city infrastructure
- Traffic congestion prediction
- Real-time alerts to nearby vehicles

---

## 🎯 Applications

- Smart City Solutions
- Emergency Medical Services
- Intelligent Traffic Management
- IoT-Based Transportation Systems

---

## 👨‍💻 Team

- **Indhudharshana G**
- **Rakshnavi P**

**Project Guide:** Dr. R. Sumathi

---

## 📄 License

This project was developed for academic and educational purposes.

---

### ⭐ If you found this project interesting, consider giving it a star!
