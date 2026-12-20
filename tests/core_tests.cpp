// hiccup-core: shared code for Hiccup Audio plug-ins
// SPDX-License-Identifier: AGPL-3.0-or-later
//
// Checks the shared FFT against a plain DFT and the WAV helpers against a round trip.
//   hiccup_core_tests <scratch folder>
#include <hiccup/Fft.h>
#include <hiccup/WavFile.h>

#include <cmath>
#include <cstdio>
#include <random>
#include <string>
#include <vector>

namespace
{
int failures = 0;
void check (bool ok, const std::string& what)
{
    failures += ok ? 0 : 1;
    std::printf ("%s  %s\n", ok ? "ok  " : "FAIL", what.c_str());
}

// Every power of two from 2 to 4096 covers both the radix-2 start and the pure radix-4 path.
void testFftMatchesDft()
{
    std::mt19937 rng (1234);
    std::uniform_real_distribution<float> dist (-1.0f, 1.0f);
    for (int size = 2; size <= 4096; size *= 2)
    {
        std::vector<float> re ((size_t) size), im ((size_t) size);
        for (int i = 0; i < size; ++i)
        {
            re[(size_t) i] = dist (rng);
            im[(size_t) i] = dist (rng);
        }
        const auto inRe = re, inIm = im;

        hiccup::SplitFft fft;
        fft.prepare (size);
        fft.forward (re.data(), im.data());

        double worst = 0.0;
        const double twoPi = 6.283185307179586476925;
        for (int k = 0; k < size; ++k)
        {
            double sr = 0.0, si = 0.0;
            for (int n = 0; n < size; ++n)
            {
                const double a = -twoPi * (double) k * (double) n / (double) size;
                sr += inRe[(size_t) n] * std::cos (a) - inIm[(size_t) n] * std::sin (a);
                si += inRe[(size_t) n] * std::sin (a) + inIm[(size_t) n] * std::cos (a);
            }
            worst = std::max (worst, std::hypot (sr - re[(size_t) k], si - im[(size_t) k]));
        }
        check (fft.size() == size && worst < 1.0e-3 * std::sqrt ((double) size),
               "FFT of size " + std::to_string (size) + " matches the DFT");

        // forward (im, re) then divide by n is the inverse.
        fft.forward (im.data(), re.data());
        double back = 0.0;
        for (int i = 0; i < size; ++i)
            back = std::max (back, (double) std::abs (re[(size_t) i] / (float) size - inRe[(size_t) i])
                                       + std::abs (im[(size_t) i] / (float) size - inIm[(size_t) i]));
        check (back < 1.0e-4, "FFT of size " + std::to_string (size) + " inverts");
    }
}

void testWavRoundTrip (const std::string& folder)
{
    hiccup::wav::Audio audio { 48000, 2, {} };
    audio.samples.assign (2, std::vector<float> (1000));
    for (size_t n = 0; n < 1000; ++n)
    {
        audio.samples[0][n] = std::sin ((float) n * 0.01f);
        audio.samples[1][n] = -0.5f + (float) n / 1000.0f;
    }
    const std::string path = folder + "/hiccup_core_roundtrip.wav";
    check (hiccup::wav::writeWav (path.c_str(), audio), "writes a WAV file");

    hiccup::wav::Audio back;
    const bool read = hiccup::wav::readWav (path.c_str(), back);
    check (read && back.rate == 48000 && back.channels == 2 && back.samples.size() == 2
               && back.samples[0].size() == 1000,
           "reads it back with the same rate, channels and length");
    check (read && back.samples == audio.samples, "the samples come back bit for bit");
    std::remove (path.c_str());

    hiccup::wav::Audio missing;
    check (! hiccup::wav::readWav ((folder + "/no_such_file.wav").c_str(), missing), "a missing file is refused");
}
} // namespace

int main (int argc, char** argv)
{
    testFftMatchesDft();
    testWavRoundTrip (argc > 1 ? argv[1] : ".");
    std::printf ("%s\n", failures == 0 ? "All passed." : "Some checks failed.");
    return failures == 0 ? 0 : 1;
}
