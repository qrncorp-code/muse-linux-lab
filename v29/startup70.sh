# Only retry early native SIGILL, never a closed or connected session.
retry_startup70() {
 local log=$1 attempt=$2 elapsed=$3
 ((attempt < 3 && elapsed <= 45)) || return 1
 grep -qE '^Muse trial status=[0-9a-f]+ signal=4 ' "$log" || return 1
 ! grep -qE '^(Browser state |Browser connection |Messages action ready|Window closed |Browser saved )' "$log"
}
retry_idle84() {
 local log=$1 attempt=$2
 ((attempt == 1)) && grep -qx 'Startup idle84' "$log" && grep -q '^Window closed frames=' "$log" && ! grep -qE '^(Browser state |Browser connection |Browser subagents |Browser saved )' "$log"
}
archive_start84() {
 local src=$1 dest=$2
 [[ -s "$src" ]] || return 0
 if [[ "$src" == status24.log && "$dest" == previous84.log ]];then
  /usr/bin/python3 -I startup192.py --archive >/dev/null 2>&1 || :
 fi
 (
  umask 077
  local tmp
  tmp=$(mktemp "${dest}.XXXXXX") || exit 1
  awk '/^Fault85 op=(xpc-field|other) area=(low|upper|arena|cache|app|other) access=(unmapped|protected|other) role=(main|worker|native|other)$|^Startup idle84$|^Browser (startup retry-ready|refresh startup|state connected|skeleton (True|False))$|^Mach switch mode=[0-6] count=[0-9]+$|^Muse trial status=[0-9a-f]+ signal=[0-9]+ rip=[0-9a-f]+$|^Window closed frames=[0-9]+$/{print}' "$src" > "$tmp"
  if [[ -s "$tmp" ]];then mv -f "$tmp" "$dest";else rm -f "$tmp";fi
 )
}
retry_xpc85() {
 local log=$1 attempt=$2 elapsed=$3 prior=$4
 (( attempt < 3 && elapsed <= 60 && prior == 0 )) || return 1
 grep -qx 'Muse trial status=8b00 signal=11 rip=7ff802b531e4' "$log" &&
 grep -q '^Fault85 op=xpc-field ' "$log" &&
 ! grep -qE '^(Startup input85|Browser (state |connection |subagents |saved |skeleton False|extension )|Messages action (registerDictationComposer|approvalSurfaceReady)|Window closed )' "$log"
}

# One fresh process, no event replay. Require a clean vault and known crash site.
retry_dispatch115() {
 local log=$1 attempt=$2 prior=$3
 (( attempt < 3 && prior == 0 )) || return 1
 LC_ALL=C awk '
 /^Browser state / { online=($0=="Browser state connected") }
 /^Browser subagents / { if ($0=="Browser subagents 0" && online) idle=1; else veto=1 }
 /^Window closed |^Startup idle84|^Browser saved |^Browser draft ignored$/ { veto=1 }
 /^Fault85 / { faults++; if ($0=="Fault85 op=other area=other access=unmapped role=worker" && online && idle) worker=1 }
 /^Vault / { vaults++; if (worker && /^Vault active=1 restored=[1-9][0-9]* commits=[0-9]+ failed=0$/) safe=1 }
 /^Muse trial / { crashes++; if (safe && $0=="Muse trial status=8b00 signal=11 rip=7ff802ceface") known=1 }
 /^Engine exit / { exits++; if (known && $0=="Engine exit 0") done=1 }
 END { exit !(done && !veto && online && faults==1 && vaults==1 && crashes==1 && exits==1) }
 ' "$log"
}

# Only one fresh launch after the observed JavaScriptCore failure. Never replay input.
retry_jsc158() {
 [[ $1 && $2 == 1 ]] || return 1
 LC_ALL=C awk '
 /^Browser state / {online=($0=="Browser state connected");idle=0}
 /^Browser subagents / {if(online && $0=="Browser subagents 0")idle=1;else veto=1}
 /^Browser skeleton / {loaded=($0=="Browser skeleton False")}
 /^Window closed |^Startup idle84|^Browser saved |^Browser draft |^Messages action (chatTurnStarted|confirmLocalUserSubmission)|^Fault85 / {veto=1}
 /^Vault / {vaults++; if(online && idle && loaded && /^Vault active=1 restored=[1-9][0-9]* commits=[0-9]+ failed=0$/)safe=1}
 /^Muse trial / {crashes++; if(safe && $0=="Muse trial status=8400 signal=4 rip=7ff904ec3be0")known=1}
 /^Engine exit / {exits++; if(known && $0=="Engine exit 0")done=1}
 END {exit !(done && !veto && online && idle && loaded && vaults==1 && crashes==1 && exits==1)}
 ' "$1"
}

# A second observed worker crash. Require a complete and idle online lifecycle.
retry_worker159() {
 [[ $2 == 1 && $3 == 0 ]] || return 1
 LC_ALL=C awk '
 /^Browser state / {online=($0=="Browser state connected"); idle=0}
 /^Browser skeleton / {loaded=($0=="Browser skeleton False")}
 /^Browser subagents / {if(online && $0=="Browser subagents 0")idle=1;else veto=1}
 /^Window closed |^Startup idle84|^Browser saved |^Browser draft |^Messages action (chatTurnStarted|confirmLocalUserSubmission)/ {veto=1}
 /^Fault85 / {faults++; if(online && idle && loaded && $0=="Fault85 op=other area=other access=unmapped role=worker")worker=1}
 /^Vault / {vaults++; if(worker && /^Vault active=1 restored=[1-9][0-9]* commits=[0-9]+ failed=0$/)safe=1}
 /^Muse trial / {crashes++; if(safe && $0=="Muse trial status=8b00 signal=11 rip=7ff802cefc04")known=1}
 /^Engine exit / {exits++; if(known && $0=="Engine exit 0")done=1}
 END {exit !(done && !veto && loaded && online && idle && faults==1 && vaults==1 && crashes==1 && exits==1)}
 ' "$1"
}
