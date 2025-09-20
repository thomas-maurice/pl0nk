# The `pl0nk` mechanical keyboard

This is the repo to hold the KiCad, CAD and firmware files for the `pl0nk` mechanical keyboard, my home-made `12x4`
ortholinear mechanical keyboard.

![The pl0nk keyboard](https://github.com/thomas-maurice/pl0nk/blob/master/assets/pl0nk.jpg?raw=true)

## What's in this repo ?

This repo contains everything you need to build your own. The KiCad project has
annotated components that will allow you to send the project directly to JLCPCB for manufacturing
with the proper bill of materials and so on. (The JLCPCB plugin for KiCad is required for that)

* The KiCad project lives in `kicad/`
* The QMK firmware lives in `firmware/` (copy this folder in your `qmk_firmware/keyboards/pl0nk`)
* The CAD files for the plates live in `CAD/`

## Why would you do that ?

I did it because I like mechanical keyboards and it was a cool challenge to build it from scratch.

## What's inside ?

![The pl0nk keyboard's circuitry](https://github.com/thomas-maurice/pl0nk/blob/master/assets/kicad.png?raw=true)

The board is powered by an RP2040 microcontroller, much like the ones you could find inside raspberry pi picos.

It also feature 10 addressable ws2812b LEDs for underglow, and cherry MX compatible hotswap socket mounts.

![The pl0nk keyboard's PCB](https://github.com/thomas-maurice/pl0nk/blob/master/assets/pcb.jpg?raw=true)

## How does it assemble ?

You can design a case for it if you want, but I suck at CAD so I designed the top and bottom plates in KiCad and got them
manufactured this way. You then sandwich the plates together and voilà !
