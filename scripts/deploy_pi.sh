#!/usr/bin/env bash
#
# Usage:
#   ./scripts/deploy_pi.sh <pi_user> <local_input_dir> <local_config_dir>
#                          [remote_dir]

set -e

PI_HOST="dspcad-emb-9.ece.umd.edu"

if [ "$#" -lt 3 ] || [ "$#" -gt 4 ]; then
    >&2 echo "Usage: $0 <pi_user> <local_input_dir> <local_config_dir> [remote_dir]"
    exit 1
fi

pi_user="$1"
input_dir="$2"
config_dir="$3"
remote_dir="${4:-/home/$pi_user/efds-run}"

pi_target="$pi_user@$PI_HOST"

if [ -z "$UXTMP" ]; then
    >&2 echo "deploy_pi.sh error: UXTMP is not set."
    >&2 echo "                    Source the DICE/ENEE408M environment first."
    exit 1
fi

if [ ! -x "$UXTMP/detect" ]; then
    >&2 echo "deploy_pi.sh error: $UXTMP/detect not found."
    >&2 echo "                    ./scripts/build.sh raspi"
    exit 1
fi

if [ ! -d "$input_dir" ]; then
    >&2 echo "deploy_pi.sh error: input directory \"$input_dir\" does not exist"
    exit 1
fi

if [ ! -d "$config_dir" ]; then
    >&2 echo "deploy_pi.sh error: config directory \"$config_dir\" does not exist"
    exit 1
fi

script_dir="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
runme_src="$script_dir/runme_pi.sh"

if [ ! -f "$runme_src" ]; then
    >&2 echo "deploy_pi.sh error: $runme_src not found"
    exit 1
fi

echo "deploy_pi.sh: target = $pi_target"
echo "deploy_pi.sh: remote dir = $remote_dir"

echo "deploy_pi.sh: creating remote directory tree on $pi_target"
ssh "$pi_target" "mkdir -p \"$remote_dir/inputs\" \"$remote_dir/config\" \"$remote_dir/results\""

echo "deploy_pi.sh: copying detect executable"
scp "$UXTMP/detect" "$pi_target:$remote_dir/"

echo "deploy_pi.sh: copying input txt files"
scp -r "$input_dir/." "$pi_target:$remote_dir/inputs/"

echo "deploy_pi.sh: copying cascade config"
scp -r "$config_dir/." "$pi_target:$remote_dir/config/"

echo "deploy_pi.sh: copying runme script"
scp "$runme_src" "$pi_target:$remote_dir/runme"

ssh "$pi_target" "chmod +x \"$remote_dir/detect\" \"$remote_dir/runme\""

echo ""
echo "deploy_pi.sh: deployment complete."
echo "  ssh $pi_target"
echo "  cd $remote_dir"
echo "  ./runme"
