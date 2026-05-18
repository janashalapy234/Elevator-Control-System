# Arduino Elevator Control System

## 📌 Description
An advanced Arduino-based elevator simulation system that controls a 4-floor model using sensors, motor drivers, and real-time floor display. The system includes automated floor movement, precise stopping, and automatic door opening and closing.

## 🎯 Features
- 4-floor selection using push buttons  
- Real-time floor detection using limit switches  
- DC motor control with direction and speed adjustment  
- Automatic door opening and closing system  
- Door limit switches with debounce protection for accuracy  
- Real-time floor display using 7-segment display  
- Holding mode for stable elevator positioning  

## 🛠️ Technologies Used
- Arduino Microcontroller  
- DC Motor + Motor Driver (L298N)  
- Push Buttons  
- Limit Switches  
- 7-Segment Display  
- Embedded C Programming  

## ⚙️ How It Works
The system receives floor requests from push buttons. The elevator moves using a DC motor controlled by direction and speed matrices for smooth travel between floors.

Limit switches detect floor positions, ensuring accurate stopping. Once the target floor is reached, the system automatically opens the doors, waits, then closes them.

Door operations are protected using debounce logic to ensure stable sensor readings and prevent false triggering.

## 🚪 Door System
- Automatic opening when reaching a floor  
- Stay-open delay for passenger simulation  
- Automatic closing after timeout  
- Debounce logic ensures safe and stable operation  

## 🔌 Components
- Arduino Board  
- DC Motor  
- Motor Driver  
- Push Buttons (A0–A3)  
- Limit Switches (Floor detection)  
- Door Limit Switches  
- 7-Segment Display  

## 📟 Control Logic Highlights
- Speed control using PWM  
- Direction control via H-bridge  
- Dynamic speed adjustment between floors  
- Holding speed to stabilize elevator at floors  
- Safety timeout for door operation  

## 📸 Project Demo
https://youtu.be/zo4vqwMjQYM?si=DwKMZVVAApJjyISs


## 👩‍💻 Author
Jana Ahmed Shalapy
