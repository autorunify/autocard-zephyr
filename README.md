# AutoCard-Zephyr

## Getting Started

[Install Dependencies](https://docs.zephyrproject.org/latest/develop/getting_started/index.html#install-dependencies)

Setup Zephyr environment

```bash
mkdir ~/nrfzephyr
cd ~/nrfzephyr

# Create a new virtual environment
python -m venv .venv

# Activate the virtual environment
source .venv/bin/activate

# Install west,pyocd
pip install west pyocd

# Get the Zephyr source code
west init -m https://github.com/autorunify/auto-card-zephyr .
west update

# Install Zephyr’s Python dependencies
west packages pip --install

# Export a Zephyr CMake package
west zephyr-export

# Install the Zephyr SDK
cd zephyr
west sdk install
```
Directory Tree

![Directory Tree](./images/00.png)

## Build the Sample

```bash
source .venv/bin/activate

west build -p always -b nrf54lxx/nrf54l15/cpuapp autocard/samples/hello_world
```

## Flash the Sample

```bash
west flash
```