# ROS2 Gait Scheduler Node

Dieses Repository enthält den Code für einen ROS2 Node, der die Gangmuster (Gaits) eines quadrupeden Roboters verwaltet und automatisch zwischen verschiedenen Modi wechselt.

## Inhalt und Zielsetzung

- **Gait-Management:** Planung und Umschaltung zwischen verschiedenen Gangmustern.
- **Automatisierung:** Dynamische Anpassung des Bewegungsablaufs anhand von Steuerbefehlen und Zustandsdaten.
- **Lehrinhalt:** Vermittlung der Grundlagen von Bewegungsplanung und Mustererkennung in der Robotik.

## Hintergrundwissen

- **Gait:** Definition und Beispiele (z. B. Gehen, Trotten) in der Beinrobotik.
- **Planung:** Wie und warum Bewegungsmuster zeitlich gesteuert werden.
- **ROS2 Kommunikation:** Weitergabe von Steuerbefehlen an nachgelagerte Nodes (z. B. den Trajectory Planner).

## Voraussetzungen

- Grundverständnis von ROS2-Nodes und -Topics.
- Basiswissen über Bewegungsabläufe in Robotern.
- Interesse an der Planung und Steuerung von komplexen Systemen.

## Aufbau des Codes

- **Eingabe:** Empfang von Steuerbefehlen (z. B. über Twist-Nachrichten).
- **Planung:** Auswahl und Anpassung des entsprechenden Gait-Modus.
- **Ausgabe:** Publizieren des aktuellen Gangplans an den Trajectory Planner.

## Wie baue und starte ich den Container?

1. Repository klonen:
   ```bash
   git clone --recurse-submodules https://github.com/wggRobotic/ros2-gait-scheduler-node.git
   cd ros2-gait-scheduler-node
2. Docker-Image bauen:
   ```bash
   docker build -t ros2-gait-scheduler-node .
3. Container starten:
   ```bash
    docker run --rm ros2-gait-scheduler-node