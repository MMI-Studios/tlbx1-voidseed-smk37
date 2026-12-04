# Official packaging input

Download the official SMK-37 Pro V016 package from M-VAVE's download page:
https://www.m-vave.com/appdownload

Place it here as `SMK-37 Pro_016.fwsc`. The packaging tool requires SHA-256
`2d98ce72530e71d617384963423820536f094501299e2cfec0a8d3c3fb6bcfb0`.
This proprietary file is not distributed with the source. Alternatively,
pass its existing location using `node tools/package.mjs --stock <path>`.
Compiling the application and simulator does not require this file.
