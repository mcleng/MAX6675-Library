<picture>
  <source media="(prefers-color-scheme: dark)" srcset="images/banner-dark.svg">
  <img alt="McLaughlin Engineering: MAX6675 Library, Arduino library" src="images/banner-light.svg" width="100%">
</picture>

> **Archived.** This project is no longer maintained or sold. The files stay here for reference. See [mclaughlin.engineering](https://mclaughlin.engineering) for current work.

MAX6675 Arduino Library
=======================
Version: **2.0.1**

This work is licensed under a <a rel="license" href="http://creativecommons.org/licenses/by-sa/3.0/">Creative Commons Attribution-ShareAlike 3.0 Unported License</a>.


Install
-------

1. On GitHub, choose _Code_, then _Download ZIP_.
2. In the Arduino IDE, choose _Sketch_, _Include Library_, _Add .ZIP Library_ and pick the file.
3. Open _File_, _Examples_, and look for `read_temp` under this library.

Name your own pin variables something other than `SCK`, such as `SCK_PIN`. Current Arduino versions already define `SCK`.


Summary
-------

The primary use of the library is to easily interface with a MAX6675 chip via it's SPI interface.  Use the following code to initialize the library.  V2 also greatly improves performance and timing of the chip for more accurate reads.  Thanks Ed!

	MAX6675 temp0(CS,SO,SCK,units);

Variables:	

*	CS is chip select pin of chip
*	SO is data out of the chip
*	SCK is the clock pin of the chip
*	units is one of the following:
	*	0 = raw 0-4095 value
	*	1 = temp in ˚C
	*	2 = temp in ˚F
	
Following this you can use the _read_temp()_ function to return the temperature as a float.

	temperature = temp0.read_temp();
