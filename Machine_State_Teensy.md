```mermaid

---
title: Teensy Machine State
---
stateDiagram-v2
    [*] --> Stream

    state if_state1 <<choice>>
    state if_state2 <<choice>>
    state if_state3 <<choice>>

    Stream --> if_state1 : Click on Start Recording Button
    
    if_state1-->if_state2 : if(Record==1 && Start_Recording_Button_First_Clicked==1)

    if_state1-->Stream : else

    if_state2-->Creat_File : if(SD Exists)

    if_state2 --> Stream : if(SD Not Exists)

    Creat_File --> if_state3 : 

    if_state3 --> RecordAndStream : if(File Created Successfully)

    if_state3 --> Stream : if(Can't create file name)

    RecordAndStream --> CleanBufferAndCloseFile : Click on Stop Recording Button

     RecordAndStream --> Stream : SD CARD is removed

    CleanBufferAndCloseFile --> Stream


```