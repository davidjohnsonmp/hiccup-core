#!/usr/bin/env bash
# hiccup-core: shared code for Hiccup Audio plug-ins
# SPDX-License-Identifier: AGPL-3.0-or-later
#
# Fills in the installer's distribution.xml for one plug-in. Kept apart from
# build_pkg.sh so it can be checked on any machine, not only on a Mac.
#
#   bash make_distribution.sh <template> <output> <name> <id> <project> <version>
set -euo pipefail

template="${1:?template}"
output="${2:?output}"
name="${3:?name}"
id="${4:?id}"
project="${5:?project}"
version="${6:?version}"

# The values go into XML and a sed replacement, so keep them to safe characters.
if [[ ! "${name}" =~ ^[A-Za-z0-9\ ._-]+$ || ! "${id}" =~ ^[a-z0-9]+$ ||
      ! "${project}" =~ ^[A-Za-z0-9_]+$ || ! "${version}" =~ ^[0-9.]+$ ]]; then
    echo "make_distribution.sh: unexpected characters in name, id, project or version" >&2
    exit 1
fi

sed -e "s/__NAME__/${name}/g" -e "s/__ID__/${id}/g" -e "s/__PROJECT__/${project}/g" \
    -e "s/__VERSION__/${version}/g" "${template}" > "${output}"
