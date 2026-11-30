# Smart Lab Guardian
### Embedded-Based Laboratory Security and Automation System

**A Smart Laboratory Management System using LPC2148 ARM7 Microcontroller and Embedded C**

---

## 1. Project Overview

Smart Lab Guardian is an embedded-based laboratory security and automation system developed using the **LPC2148 ARM7 microcontroller** and Embedded C.

The system provides controlled laboratory access through password-based authentication and monitors laboratory operating hours using the Real-Time Clock (RTC). It integrates an IR remote control for wireless operation of electrical devices and interrupt-based emergency control for enhanced safety.

The system also provides real-time time/date information and device status on an LCD display, making laboratory access and device management more convenient, secure, and efficient.

## 2. Objectives

- Implement password-based authentication to prevent unauthorized access.
- Monitor laboratory operating hours using RTC.
- Provide an LCD and keypad interface for user interaction.
- Enable wireless device control using an IR remote.
- Implement emergency control using external interrupts.
- Display real-time device status.
- Improve laboratory security and energy management.

## 3. Key Features

- **Password Authentication:** Secure laboratory access using a 4-digit password.
- **Login Protection:** Three incorrect attempts trigger a 5-second lockout.
- **RTC Integration:** Displays real-time clock and date.
- **RTC Configuration:** Allows selective time and date modification through an interrupt-based editing interface.
- **Fixed Laboratory Timings:** Access is permitted between 09:00 AM and 08:00 PM.
- **IR Remote Control:** Wireless control of two connected devices using RC5 protocol.
- **Emergency Control:** External interrupt immediately switches OFF both devices.
- **LCD Monitoring:** Displays login information, time, date, and device statuses.

## 4. Hardware Requirements

| Component | Purpose |
|---|---|
| LPC2148 Development Board | Main controller |
| 16×2 LCD | Display interface |
| 4×4 Matrix Keypad | Password entry and RTC editing |
| TSOP1738 IR Receiver | IR signal reception |
| IR Remote | Wireless device control |
| 2 LEDs | Represent controlled devices |
| Active Buzzer | Provides audio alerts and emergency notifications |
| Power Supply | Circuit power |
| Connecting Wires | Hardware interfacing |

## 5. Software Requirements

- Keil µVision IDE
- LPC2148 Device Support
- Embedded C
- Flash Magic
- Proteus Design Suite (for simulation)
- LPC2148 peripheral header and source files

## 6. Hardware Connections

| Module | LPC2148 Pin |
|---|---|
| LCD Data | P0.8 – P0.15 |
| LCD RS | P0.16 |
| LCD RW | P0.17 |
| LCD EN | P0.18 |
| Keypad | P1.16 – P1.23 |
| LED 1 | P1.25 |
| LED 2 | P1.26 |
| BUZZER | P0.31 |
| TSOP1738 OUT | P0.7 |
| EINT0 – Emergency | P0.1 |
| EINT1 – RTC Editing | P0.3 |

**Note:** Both LEDs operate with active-LOW logic (LOW = ON, HIGH = OFF).

## 7. System Block Diagram

The LPC2148 acts as the central processing unit, receiving inputs from the keypad, IR receiver, and external interrupts while controlling the LCD and connected devices.

 <img width="1417" height="478" alt="image" src="https://github.com/user-attachments/assets/2aa3667b-d9e2-453a-8c8a-816c85d9af4c" />



## 8. Working Principle

1. The system initializes the LPC2148 peripherals, LCD, keypad, RTC, LEDs, and IR receiver.
2. The LCD displays the login interface.
3. The user enters the password through the keypad.
4. The system verifies the entered password. Three consecutive incorrect attempts result in a 5-second lockout.
5. After successful authentication, the system checks the current time against the configured laboratory timings (09:00 AM–08:00 PM).
6. During permitted hours, the system displays the current time and connected device statuses.
7. The IR remote enables wireless control of the two devices.
8. The RTC editing interrupt allows selective modification of time and date.
9. The emergency interrupt switches OFF both connected devices.

## 9. Build and Execution Instructions

### Step 1: Hardware Setup
- Connect the LPC2148 development board with the LCD, keypad, TSOP1738 receiver, and LEDs.
- Follow the hardware connection table.
- Ensure proper power supply and common ground.

### Step 2: Software Setup
- Install Keil µVision with LPC2148 device support.
- Open the project source files.
- Add all required `.c` and `.h` files to the Keil project.
- Select LPC2148 as the target microcontroller.

### Step 3: Compile the Program
- Build the project in Keil µVision.
- Resolve any compilation errors.
- Generate the HEX file.

### Step 4: Flash the Microcontroller
- Connect the LPC2148 board through UART0.
- Put the board into programming mode.
- Open Flash Magic and select the LPC2148 device.
- Load and program the generated HEX file.

### Step 5: Execute the Project
- Switch the development board to execution mode.
- Reset the board.
- Observe the LCD login screen.
- Enter the correct password and test the system functionalities.

## 10. Testing and Results

The system was tested for its major functionalities, including authentication, RTC operation, laboratory timing restrictions, IR remote control, and emergency handling.

| Test Case | Expected Result |
|---|---|
| Correct Password | Successful Login |
| Incorrect Password | Invalid Password Message |
| Three Incorrect Attempts | 5-Second Lockout |
| Login During Lab Hours | Access Permitted |
| Login Outside Lab Hours | Outside Lab Timings Message |
| RTC Editing | Selected Fields Updated |
| IR Remote Button 1 | LED 1 Toggles |
| IR Remote Button 2 | LED 2 Toggles |
| Emergency Interrupt | Both LEDs OFF |
| Device Monitoring | Correct Device Status Displayed |

The integrated system successfully demonstrated its intended functionalities during hardware testing.

## 11. Challenges Faced and Solutions

| Challenge | Solution |
|---|---|
| IR receiver malfunction after integration | Resolved GPIO pin conflicts and integrated RC5 decoding into the main program |
| LCD and IR receiver pin conflict | Shifted TSOP1738 output to P0.7 |
| Keypad operation affecting LED states | Corrected GPIO handling using IOSET1 and IOCLR1 masks |
| LCD status information overlapping | Modified display refresh logic to update the required display area |
| Selective RTC editing | Implemented cursor-based editing for individual time and date fields |
| Emergency control | Implemented external interrupt-based switching of both devices |

## 12. Future Enhancements

- **IoT Integration:** Enable remote monitoring and control through a web dashboard.
- **RFID Authentication:** Introduce RFID-based laboratory access.
- **Data Logging:** Maintain laboratory entry and device usage records.
- **Energy Monitoring:** Monitor power consumption using voltage and current sensors.
- **Mobile Application:** Develop an application for real-time monitoring.
- **Advanced Security:** Implement multiple user accounts and access levels.

## 13. Project Repository Structure

```text
Smart-Lab-Guardian/
│
├── README.md
├── Source_Code/
├── Circuit_Diagrams/
├── Project_Images/
├── Simulation/
├── Testing_Results/
└── Documentation/
```

Refer to the respective folders for source code, circuit diagrams, simulation files, hardware photographs, and testing evidence.

## 14. Project Demonstration

**Circuit Diagram:** 

<img width="1536" height="550" alt="image" src="https://github.com/user-attachments/assets/acc97d48-53a7-418c-9580-86761f1c410c" />



**Simulation:** 

<img width="866" height="796" alt="image" src="https://github.com/user-attachments/assets/6596ab93-0ebb-41c0-a083-2945d326616f" />



**Output Screenshots:** 

<img width="1599" height="1599" alt="image" src="https://github.com/user-attachments/assets/e71f693e-d814-4258-ab0d-4c4e5369de9a" />
<img width="1599" height="1599" alt="image" src="https://github.com/user-attachments/assets/0476b730-c24d-414e-aad7-a9df4901d150" />
<img width="1599" height="1599" alt="image" src="https://github.com/user-attachments/assets/8945aa63-9f63-44d5-9ccb-153e285f84fe" />
<img width="1599" height="1599" alt="image" src="https://github.com/user-attachments/assets/9846f4cb-a1d9-411f-8beb-81e75b9e20dc" />
<img width="1599" height="1599" alt="image" src="https://github.com/user-attachments/assets/b6770756-4bc4-40c6-b87e-bd1ae8aa7037" />



## Author

**Susmita Paskanti**

B.Tech – Electronics and Telecommunication Engineering

**Project Domain:** Embedded Systems | ARM7 | Embedded C | Hardware Interfacing | Automation

---

*This project was developed as a hands-on implementation of embedded system concepts, microcontroller interfacing, peripheral programming, and hardware-based automation.*
