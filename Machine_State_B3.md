```mermaid

---
title: Teensy Machine State
---
stateDiagram-v2

state if_state1 <<choice>>
state if_state2 <<choice>>

    [*] -->DefaultState: Power On BRAMS BIO BOX
    
     DefaultState-->Stream : Running Streaming from the Computer Application

     DefaultState-->if_state2 : Click on Start Recording Button

    if_state2-->Record : if(SD Exists)

    Record-->RecordAndStream : Run Streaming from the Computer Application

    Record-->DefaultState : Click on Stop Recording Button || SD CARD is removed

    if_state2 --> DefaultState : if(SD Not Exists)

    Stream --> if_state1 : Click on Start Recording Button

    if_state1-->RecordAndStream : if(SD Exists)

    if_state1 --> Stream : if(SD Not Exists)


    RecordAndStream --> Stream : Click on Stop Recording Button || SD CARD is removed

    RecordAndStream --> Record : Stop Streaming from the Computer Application

```