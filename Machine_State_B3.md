```mermaid

---
title: Teensy Machine State
---
stateDiagram-v2
    [*] --> Stream


    state if_state1 <<choice>>

    Stream --> if_state1 : Click on Start Recording Button

    if_state1-->RecordAndStream : if(SD Exists)

    if_state1 --> Stream : if(SD Not Exists)


    RecordAndStream --> Stream : Click on Stop Recording Button || SD CARD is removed

```