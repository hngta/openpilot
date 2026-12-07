#!/usr/bin/env bash

export OMP_NUM_THREADS=1
export MKL_NUM_THREADS=1
export NUMEXPR_NUM_THREADS=1
export OPENBLAS_NUM_THREADS=1
export VECLIB_MAXIMUM_THREADS=1

# models get lower priority than ui
# - ui is ~5ms
# - modeld is 20ms
# - DM is 10ms
# in order to run ui at 60fps (16.67ms), we need to allow
# it to preempt the model workloads. we have enough
# headroom for this until ui is moved to the CPU.
export QCOM_PRIORITY=12

# The legacy comma three and its variants keep Dragonpilot's existing images.
AGNOS_MANIFEST="system/hardware/tici/agnos.json"
AGNOS_MODERN=0
export AGNOS_VERSION="${AGNOS_VERSION:-18.4}"
if [ -f /AGNOS ]; then
  case "$(tr -d '\000' < /sys/firmware/devicetree/base/model 2>/dev/null)" in
    "comma tizi"|"comma mici")
      # Update this version and its matching manifest together after image validation.
      AGNOS_VERSION="20.8"
      AGNOS_MANIFEST="system/hardware/tici/agnos_modern.json"
      AGNOS_MODERN=1
      ;;
  esac
fi
export AGNOS_MODERN

agnos_update_required() {
  local current="$1"
  [ "$current" != "$AGNOS_VERSION" ] || return 1
  if [ "$AGNOS_MODERN" = "1" ] && [[ "$current" =~ ^[0-9]+(\.[0-9]+)+$ ]]; then
    # A newer modern image should not be downgraded by an older checkout.
    [ "$(printf '%s\n' "$current" "$AGNOS_VERSION" | sort -V | tail -n 1)" = "$AGNOS_VERSION" ]
  else
    return 0
  fi
}

export STAGING_ROOT="/data/safe_staging"
