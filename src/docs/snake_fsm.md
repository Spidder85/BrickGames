# Snake FSM

```mermaid
stateDiagram-v2
    [*] --> Start
    Start --> Spawn: Start
    Spawn --> Move: Snake + apple initialized
    Move --> Shift: Timer expired / hold Down
    Move --> Pause: Pause
    Shift --> Move: Successful step
    Shift --> Spawn: Apple eaten
    Shift --> GameOver: Wall or self collision
    Shift --> Victory: Length == 200
    Pause --> Move: Pause
    Move --> Terminate: Terminate
    Pause --> Terminate: Terminate
    GameOver --> Start: Start
    Victory --> Start: Start
    GameOver --> Terminate: Terminate
    Victory --> Terminate: Terminate
```
