# Shared isolated GTK runtime. Only accept trusted launcher arguments.
desktop_worker() {
 local profile=$1 code=$2 runtime
 local -a resources
 shift 2
 case "$profile" in
  desktop) resources=(-p MemoryHigh=infinity -p MemoryMax=infinity); runtime=infinity ;;
  test) resources=(-p MemoryHigh=1550M -p MemoryMax=1950M -p TasksMax=128); runtime=84 ;;
  *) return 2 ;;
 esac
 exec systemd-run "$@" --pipe --wait --collect -p DynamicUser=yes -p NoNewPrivileges=yes -p PrivateNetwork=yes -p PrivateDevices=yes -p PrivateTmp=yes -p ProtectSystem=strict -p ProtectHome=yes -p "InaccessiblePaths=/opt /srv /mnt /media /var/lib /var/log -/run/user -/run/dbus" -p ProtectKernelTunables=yes -p ProtectControlGroups=yes -p ProtectKernelModules=yes -p RuntimeMaxSec="$runtime" "${resources[@]}" -p LimitCORE=0 -p CapabilityBoundingSet= -E HOME=/tmp -E NO_AT_BRIDGE=1 -E LIBGL_ALWAYS_SOFTWARE=1 -E WEBKIT_DMABUF_RENDERER_FORCE_SHM=1 -E LP_NUM_THREADS=2 /usr/bin/xvfb-run -a -s '-screen 0 1024x768x24 -nolisten tcp' /usr/bin/python3 -I -c "$code"
}
