# Bosch Sensor SDK Setup

This project uses the onboard sensors on the BlackIoT Polverine board:

- **BMV080**: PM1, PM2.5, and PM10
- **BME690/BSEC**: temperature, relative humidity, pressure, and VOC/IAQ-related outputs

The Bosch SDK files are not committed to GitHub. Each contributor must download them separately and place the required files locally.

## Required downloads

Download the following from Bosch Sensortec:

1. **BMV080 SDK 11.2.0**
- https://www.bosch-sensortec.com/en/software-tools/software/previous-sdk-bmv-080-versions

2. **BSEC 3.3.x** for the BME690

- https://www.bosch-sensortec.com/en/software-tools/software/bme688-and-bme690-software

The BlackIoT demo may reference an older BSEC version. The currently used local package is:

```text
bsec_v3-3-0-1
```

If the project does not build with this BSEC version, check the compiler error before changing files. Do not rename libraries to pretend that they are another version.

## Local SDK download location

Extract the Bosch packages outside the Git repository.

```text
C:\Users\<username>\BoschSDKs\
├── bmv080-sdk-v11-2-0\
└── bsec_v3-3-0-1\
```

## Project-local SDK layout

Inside the project, create the following folders:

```text
IndoorAirQualityComfortMonitor/
├── firmware/
│   ├── include/
│   └── src/
├── lib/
│   ├── BoschBMV080/
│   │   ├── include/
│   │   └── lib/
│   └── BoschBSEC/
│       ├── include/
│       ├── lib/
│       └── config/
└── platformio.ini
```

The `lib/` folders contain local SDK copies and are ignored by Git.

## BMV080 files

Copy these headers:

```text
\BoschSDKs\bmv080-sdk-v11-2-0\api\inc\bmv080.h
\BoschSDKs\bmv080-sdk-v11-2-0\api\inc\bmv080_defs.h
```

to:

```text
lib\BoschBMV080\include\
```

For the Polverine ESP32-S3, copy these libraries:

```text
\BoschSDKs\bmv080-sdk-v11-2-0\api\lib\xtensa_esp32s3\xtensa_esp32s3_elf_gcc\release\lib_bmv080.a
\BoschSDKs\bmv080-sdk-v11-2-0\api\lib\xtensa_esp32s3\xtensa_esp32s3_elf_gcc\release\lib_postProcessor.a
```

to:

```text
lib\BoschBMV080\lib\
```
# IMPORTANT RENAME THESE FILES TO THE FOLLOWING:
```
libbmv080.a
libpostProcessor.a
```


## BSEC files

Copy these headers:

```text
\BoschSDKs\bsec_v3-3-0-1\release_bin\IAQ\inc\bsec_datatypes.h
\BoschSDKs\bsec_v3-3-0-1\release_bin\IAQ\inc\bsec_interface.h
\BoschSDKs\bsec_v3-3-0-1\examples\BSEC_Integration_Examples\src\bme69x\bme69x.h
\BoschSDKs\bsec_v3-3-0-1\examples\BSEC_Integration_Examples\src\bme69x\bme69x_defs.h
```

to:

```text
lib\BoschBSEC\include\
```
Copy this file:
```text
\BoschSDKs\bsec_v3-3-0-1\examples\BSEC_Integration_Examples\src\bme69x\bme69x.c
```

to:

```text
lib\BoschBSEC\src\
```

For the ESP32-S3, copy:

```text
\BoschSDKs\bsec_v3-3-0-1\release_bin\IAQ\bin\esp\esp32_s3\libalgobsec.a
```

to:

```text
lib\BoschBSEC\lib\
```

## BSEC configuration profile

For a 3.3 V Polverine board with a normal indoor-monitoring sample rate, use:

```text
bme690_iaq_33v_3s_4d
```

Copy the contents of:

```text
\BoschSDKs\bsec_v3-3-0-1\release_bin\IAQ\config\bme690_iaq_33v_3s_4d\
```

to:

```text
lib\BoschBSEC\config\
```

FYI: The `33v` indicates the supply-voltage profile, `3s` is the sampling interval, and `4d` is the BSEC history period.