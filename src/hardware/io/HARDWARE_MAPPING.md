# 🔌 Hardware Abstraction Layer (HAL) Guide

> **Project:** Firmware-V-Zeph  
> **Status:** Scalable & Decoupled Architecture

---

## 🎯 Goal

Ensure that **application logic never depends on physical pins**.

This allows you to:
- Swap microcontrollers
- Change PCB layouts
- Modify pin assignments

…without changing application code — only the `.overlay` file needs updates.

---

## 🗺️ Mapping Architecture

| Level        | File Type    | Responsibility |
|-------------|-------------|----------------|
| Physical     | `.overlay`   | Defines port, pin, and active state (HIGH/LOW). |
| Bridge       | `.overlay`   | Creates a generic software alias (e.g., `out0`). |
| Abstraction  | `gpio_mgr.h` | Defines human-readable enum names. |
| Driver Layer | `gpio_mgr.c` | Maps enum to Zephyr GPIO structures. |

---

## 🛠️ Step-by-Step: Adding a New GPIO

### 1️⃣ Define in Devicetree

Add a node in `nucleo_f767zi.overlay`:

```dts
my_device: device_node {
    gpios = <&gpiob 0 GPIO_ACTIVE_HIGH>;
};
```

> Always use clear and unique hardware labels.

---

### 2️⃣ Create Devicetree Alias

Add alias in root node:

```dts
/ {
    aliases {
        out2 = &my_device;
    };
};
```

---

### 3️⃣ Update C Enum

In `gpio_mgr.h`:

```c
typedef enum {
    IO_OUT_0,
    IO_OUT_1,
    IO_MY_NEW_DEVICE,
    IO_OUT_MAX
} io_output_t;
```

---

### 4️⃣ Map in GPIO Manager

In `gpio_mgr.c`:

```c
[IO_MY_NEW_DEVICE] = GPIO_DT_SPEC_GET(DT_ALIAS(out2), gpios),
```

---

## 💡 Maintainability Guidelines

### ⚡ Active State Handling

If a signal is active-low, define it in `.overlay`:

```dts
GPIO_ACTIVE_LOW
```

Then always control GPIO like this:

```c
gpio_pin_set(dev, 1);  // Always means ON logically.
```

Zephyr handles polarity automatically.

---

### 🧼 Clean Builds

If devicetree changes cause issues:

```bash
west build -p always -b nucleo_f767zi
```

---

## 🚫 Forbidden Practices

❌ No `device_get_binding("GPIOB")` in application code  
❌ No hardcoded pin numbers (e.g., 13)  
❌ No board-specific logic in `main.c`  

---

## 🧾 Author

Created by: Shahima K K
