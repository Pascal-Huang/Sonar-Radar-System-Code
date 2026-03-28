# Sonar-Radar-System-Code
The Sonar Rader System is a smart, interactive perimeter defense prototype built for the ESP32. 
It uses an HC-SR04 ultrasonic sensor and a 360 degree servo motor to continuously sweep and map its environment.

Core Features:

1. Autonomous Patrol & Target Lock: 
      - The turret scans automatically, instantly freezing 
        its sweep and triggering a visual LED alarm when an object 
        breaches the 10cm perimeter.

2. Manual Override: 
      - A hardware interrupt via a joystick click allows operators 
        to break out of the automation loop and steer the radar manually 
        using analog thumbstick controls.

3. Non-Blocking Architecture: Built entirely without delay(), ensuring the system can process sonar pulses, joystick clicks, and LED strobes simultaneously without lagging.

4. Live Telemetry: 
      - Streams real-time coordinate data (angle and distance) via 
        Serial to power a custom web-based radar visualizer.
