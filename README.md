# Firmware-V-Zeph

This repository contains the application firmware for the **Nucleo-L053R8 (STM32L0 series)** built using the **Zephyr RTOS**.
It is structured as a **T2 (Star Topology)** application to maintain clean version control.

---

## 🛠 Prerequisites

Make sure the following tools are installed before building:

* Zephyr SDK (v1.0.1 or higher)
* Python Virtual Environment (located in workspace root)
* 7-Zip (added to System PATH)

---

## 🚀 Build Environment Setup

Before building, activate your Python virtual environment:

```powershell
..\.venv\Scripts\Activate.ps1
```

---

## 🏗 Build Instructions

To perform a clean build for the Nucleo-L053R8:

```powershell
west build -p always -b nucleo_l053r8
```

---

## 📊 Build Summary & Diagnostics

Zephyr provides several tools to monitor memory usage and configuration.

### 1. Memory Usage Reports

The STM32L053R8 has limited resources (**64KB Flash / 8KB RAM**), so tracking usage is important.

* **Flash (ROM) Report**

  ```bash
  west build -t rom_report
  ```

* **RAM Report**

  ```bash
  west build -t ram_report
  ```

* **Visual Analysis**

  ```bash
  west build -t rom_plot
  ```

  *(Opens a sunburst chart in your browser)*

---

### 2. Hardware Configuration (Devicetree)

The final hardware configuration after merging all overlays.

**Path:**

```
build/zephyr/zephyr.dts
```

Use this file to verify:

* GPIO pin assignments
* Peripheral clock configuration

---

### 3. Software Configuration (Kconfig)

Shows enabled drivers and kernel features.

**Path:**

```
build/zephyr/.config
```

---

## 📂 Key Build Artifacts

| Artifact | Location                | Description                          |
| -------- | ----------------------- | ------------------------------------ |
| Binary   | build/zephyr/zephyr.bin | Final firmware to flash              |
| Hex File | build/zephyr/zephyr.hex | Alternative flash format             |
| ELF File | build/zephyr/zephyr.elf | Contains debug symbols for debugging |

---

## 🖇 Version Control & Workspace Topology

This project follows the **Zephyr T2 (Star Topology)** approach.

### How it works:

* **This Repository**
  Tracks only the `Firmware-V-Zeph` application folder

* **Zephyr Kernel**
  `zephyr/` and `modules/` are external dependencies

* **.gitignore**
  The `build/` folder is ignored to keep the repository clean

---

## 🔁 Recreating the Environment

To set up this project on another machine:

```bash
west init -l Firmware-V-Zeph
west update
```

---

## 🌿 Branching Strategy

Create a new branch for features:

```bash
git checkout -b feature-uart-debug
```

---

## ✅ Best Practices

* Commit frequently for firmware logic changes
* Keep dependencies updated using `west update`
* Avoid committing build artifacts
* Use descriptive branch names

---

## 👤 Maintained by

**Shahima K K**
