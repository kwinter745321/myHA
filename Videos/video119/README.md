# README.md - Video 119

06 December 2026

# Scope
This is video 119 on a Home Assistant ESPHome/LVGL embedded solution. In today’s video we  demonstrate the CYD eReminder program. This program provides a framework for developing dynamic screens.  This video describes the design and the obstacles we overcame.  The Test Rig consists of an ESP32-3248S035 Device and a ST7796 (320x480) touchscreen display.  

In this video:
 - Demonstrate the CYD e-Reminder program
 - Briefly explain the design approach 
 - Review the obstacles 
 - Summarize our key learnings

The code for this video is available at the GitHub site:
https://github.com/kwinter745321/myHA/tree/main/Videos/video119


# Files
The listitems.h (C++ routines) is a file that you must copy to you Home Assistant system. We placed our file in the same directory that the other YAML files (like mypanel.yaml) reside.  We use the Home Assistant APP (formerly called Add-On) to place files.  When using the File Editor click on the Folder icon to see the various directories.  Then click until you see "esphome" as one of the directories.  Now, click "esphome" to see its directories and files.  Click the Arrow Up icon to invoke the "Upload File" utility.  

 - YAML

   - mypanel.yaml

 - Files

   - listitems.h
   