# hanoi

Solve the Hanoi problem from any starting position. 
```
$ hanoi 213 3
Disk 2: 1 -> 3
Disk 1: 2 -> 3
```

In ```hanoi PEGS TARGET``` recursive algorithm moves all disks from ```PEGS``` starting rods (disks are listed from the smallest to the biggest) to the ```TARGET``` rod. It also reports all movements. Number of disks is from 1 to 20, each rod number is from 1 to 3.

Animation of movements (default movement delay is 0.25 sec.):
```
$ hanoi -a PEGS TARGET
```

Animation of movements with delay SEC (in seconds):
```
$ hanoi -a -t SEC PEGS TARGET
```