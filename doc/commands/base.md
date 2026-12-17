# Base functions

## Evaluate

Evaluate the object at stack level 1.

Mapped to the _ R/S _ key

`X` ▶ Result of `X` evaluation

## ParallelEval

Evaluate the same program in several instances, and return the list of what
the instances gave. The shorter spelling is ParEval. This is meant for
simulations by random draws, such as the Monte-Carlo method, where the same
computation is repeated a large number of times.

```rpl
42 RandomSeed
« 0 1 100 START RandomNumber + NEXT 100 ÷ » 4 ParallelEval
@ Expecting { 0.50086 79120 05 0.49369 21546 02 0.52791 61196 94 0.44318 80542 59 }
```

`Program` `Count` ▶ `{ Result1 ... ResultCount }`

On a computer, each instance is a copy of the calculator that runs on its own
processor core. The evaluations then take about the time of a single one, as
long as there are at least as many cores as instances.

Each instance draws its random numbers from a stream of its own, derived from
the seed of the generator and from the rank of the instance. The instances
therefore give different draws, and a given seed gives the same list again.
After the command, the generator is on yet another stream.

* The result of an instance is what its program leaves on the stack. If the
  program leaves anything other than one object, the result is the list of
  what it left.

* An instance works on a copy of the calculator. What it stores in a variable
  or changes in the settings is lost when it ends. The program must leave on
  the stack everything that is to be kept.

* An error in an instance stops the command with that error. The _EXIT_ key
  stops all the instances.

* The number of instances is between 1 and 256.

Where the system cannot duplicate a running program, which is the case of the
hardware calculators, the instances are evaluated one after the other. They
use the same streams of random numbers, so that the results are the same, but
what an instance stores is then kept. A program should not depend on either
behavior.

## Negate

Negate the value in level 1.

Mapped to the _ +/- _ key

`X` ▶ `0-X`

## Inv

Invert the value in level 1

Mapped to the _ 1/X _ key

`X` ▶ `1/X`


