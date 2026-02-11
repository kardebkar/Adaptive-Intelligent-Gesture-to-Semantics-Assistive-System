# Diagrams

## Block diagram (high level)

```mermaid
flowchart LR
  subgraph Wearable Glove
    F[Flex Sensors] --> ADC[ADC / Analog Read]
    IMU[Optional IMU] --> I2C[I2C Read]
  end

  ADC --> PRE[Filter + Normalize]
  I2C --> PRE

  PRE --> CLS[Classifier
(threshold or ML)]
  CLS --> MAP[Action Map + Safety FSM]
  MAP --> LCD[LCD Text Output]
  MAP --> RELAY[Relay Control]
  MAP --> GSM[GSM SMS Alert]
  MAP --> BT[Optional BLE / Phone App]
```

## Appliance safety state machine

```mermaid
stateDiagram-v2
  [*] --> Idle
  Idle --> Candidate : gesture detected
  Candidate --> Confirm : held >= HOLD_MS
  Confirm --> Execute : confirmed (optional)
  Execute --> Cooldown
  Cooldown --> Idle : after COOLDOWN_MS
  Candidate --> Idle : gesture lost / low confidence
  Confirm --> Idle : confirm window expired
```

