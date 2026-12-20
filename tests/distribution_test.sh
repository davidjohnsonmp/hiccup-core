#!/usr/bin/env bash
# hiccup-core: shared code for Hiccup Audio plug-ins
# SPDX-License-Identifier: AGPL-3.0-or-later
#
# Checks that the installer's distribution.xml comes out right for each plug-in.
#   bash tests/distribution_test.sh <hiccup-core folder>
set -euo pipefail

core="${1:?hiccup-core folder}"
work="$(mktemp -d)"
trap 'rm -rf "${work}"' EXIT

make() {
    bash "${core}/packaging/macos/make_distribution.sh" "${core}/packaging/macos/distribution.xml.in" \
        "${work}/out.xml" "$@"
}

make "Noise Suppression" noisesuppression NoiseSuppression 1.0.0
grep -q "<title>Noise Suppression</title>" "${work}/out.xml"
grep -q 'id="com.hiccupaudio.noisesuppression.au" version="1.0.0" onConclusion="none">NoiseSuppression-AU.pkg' "${work}/out.xml"
grep -q 'id="com.hiccupaudio.noisesuppression.vst3" version="1.0.0" onConclusion="none">NoiseSuppression-VST3.pkg' "${work}/out.xml"
if grep -q "__" "${work}/out.xml"; then
    echo "A placeholder was left in distribution.xml" >&2
    exit 1
fi

make Colgate colgate Colgate 1.5.0
grep -q 'id="com.hiccupaudio.colgate.au" version="1.5.0" onConclusion="none">Colgate-AU.pkg' "${work}/out.xml"

# Characters that could break the XML or sed are refused.
if make "Bad/Name" x Bad 1.0.0 2> /dev/null; then
    echo "A name with a slash was accepted" >&2
    exit 1
fi

bash -n "${core}/packaging/macos/build_pkg.sh"
echo "distribution.xml checks passed"
