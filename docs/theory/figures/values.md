# Measured values

Written by `make theory-figs` (tests/theory_figs.c); do not edit by hand.

| Figure | Case | Value |
|---|---|---|
| Fermat | n1 = 1.000, n2 = 1.000 | least-path crossing x = 0.000000013, Snell crossing x = 0.000000000, difference 1.3e-08 |
| Fermat | n1 = 1.000, n2 = 1.500 | least-path crossing x = 0.362650237, Snell crossing x = 0.362650206, difference 3.1e-08 |
| Fermat | n1 = 1.500, n2 = 1.000 | least-path crossing x = -0.362650174, Snell crossing x = -0.362650206, difference 3.2e-08 |
| refraction | air to water | largest refraction angle 48.6066 deg |
| refraction | air to glass | largest refraction angle 41.8103 deg |
| refraction | glass to air | critical angle 41.8103149 deg |
| refraction | water to air | critical angle 48.6066264 deg |
| rays | incidence 10 deg | transmitted, leaves at 15.0981 deg from the normal |
| rays | incidence 20 deg | transmitted, leaves at 30.8659 deg from the normal |
| rays | incidence 30 deg | transmitted, leaves at 48.5904 deg from the normal |
| rays | incidence 40 deg | transmitted, leaves at 74.6186 deg from the normal |
| rays | incidence 50 deg | reflected, leaves at 50.0000 deg from the normal |
| rays | incidence 60 deg | reflected, leaves at 60.0000 deg from the normal |
| rays | incidence 70 deg | reflected, leaves at 70.0000 deg from the normal |
| rays | glass to air | 4 transmitted, 3 reflected; critical angle 41.8103 deg |
| Fresnel | air to glass | normal incidence R = 0.040000; Brewster angle 56.3099 deg, Rp there 0 |
| Fresnel | glass to air | Brewster angle 33.6901 deg, Rp there 4.5e-33; R = 1 from 41.8103 deg |
| layers | 1.0, 1.5, 1.2, 1.8, 1.333 at 20 deg | exit 14.867183 deg, arcsin(n0 sin t0 / n4) = 14.867183 deg |
| layers | 1.0, 1.5, 1.2, 1.8, 1.333 at 40 deg | exit 28.829923 deg, arcsin(n0 sin t0 / n4) = 28.829923 deg |
| layers | 1.0, 1.5, 1.2, 1.8, 1.333 at 60 deg | exit 40.517591 deg, arcsin(n0 sin t0 / n4) = 40.517591 deg |
| layers | 1.6, 1.4, 1.0, 1.4 at 50 deg | 1 reflection, returns at 50.000000 deg |
| lens rays | object at (-150, 0), 5 mm lens | image at (304.0679, 0.0000) mm |
| lens rays | object at (-150, 8), 5 mm lens | image at (299.6494, -15.6282) mm |
| lens image | 28 traced images, h = 0.0002 f | largest relative error of s' 2.90e-06, of the magnification 2.81e-06 |
| lens shape | q = -2.00, h = f / 100 | (1/s' - 1/f) f^3 / h^2 = 9.67757, third order 9.66667 |
| lens shape | q = -1.75, h = f / 100 | (1/s' - 1/f) f^3 / h^2 = 8.16428, third order 8.15625 |
| lens shape | q = -1.50, h = f / 100 | (1/s' - 1/f) f^3 / h^2 = 6.79746, third order 6.79167 |
| lens shape | q = -1.25, h = f / 100 | (1/s' - 1/f) f^3 / h^2 = 5.57700, third order 5.57292 |
| lens shape | q = -1.00, h = f / 100 | (1/s' - 1/f) f^3 / h^2 = 4.50281, third order 4.50000 |
| lens shape | q = -0.75, h = f / 100 | (1/s' - 1/f) f^3 / h^2 = 3.57481, third order 3.57292 |
| lens shape | q = -0.50, h = f / 100 | (1/s' - 1/f) f^3 / h^2 = 2.79291, third order 2.79167 |
| lens shape | q = -0.25, h = f / 100 | (1/s' - 1/f) f^3 / h^2 = 2.15705, third order 2.15625 |
| lens shape | q = 0.00, h = f / 100 | (1/s' - 1/f) f^3 / h^2 = 1.66718, third order 1.66667 |
| lens shape | q = 0.25, h = f / 100 | (1/s' - 1/f) f^3 / h^2 = 1.32326, third order 1.32292 |
| lens shape | q = 0.50, h = f / 100 | (1/s' - 1/f) f^3 / h^2 = 1.12526, third order 1.12500 |
| lens shape | q = 0.75, h = f / 100 | (1/s' - 1/f) f^3 / h^2 = 1.07316, third order 1.07292 |
| lens shape | q = 1.00, h = f / 100 | (1/s' - 1/f) f^3 / h^2 = 1.16694, third order 1.16667 |
| lens shape | q = 1.25, h = f / 100 | (1/s' - 1/f) f^3 / h^2 = 1.40661, third order 1.40625 |
| lens shape | q = 1.50, h = f / 100 | (1/s' - 1/f) f^3 / h^2 = 1.79218, third order 1.79167 |
| lens shape | q = 1.75, h = f / 100 | (1/s' - 1/f) f^3 / h^2 = 2.32367, third order 2.32292 |
| lens shape | q = 2.00, h = f / 100 | (1/s' - 1/f) f^3 / h^2 = 3.00113, third order 3.00000 |
| lens aperture | h / f = 0.00100 | f / s' - 1 = 1.6667e-06, third order 1.6667e-06 |
| lens aperture | h / f = 0.00158 | f / s' - 1 = 4.1865e-06, third order 4.1865e-06 |
| lens aperture | h / f = 0.00251 | f / s' - 1 = 1.0516e-05, third order 1.0516e-05 |
| lens aperture | h / f = 0.00398 | f / s' - 1 = 2.6416e-05, third order 2.6415e-05 |
| lens aperture | h / f = 0.00631 | f / s' - 1 = 6.6359e-05, third order 6.6351e-05 |
| lens aperture | h / f = 0.01000 | f / s' - 1 = 1.6672e-04, third order 1.6667e-04 |
| lens aperture | h / f = 0.01585 | f / s' - 1 = 4.1897e-04, third order 4.1865e-04 |
| lens aperture | h / f = 0.02512 | f / s' - 1 = 1.0536e-03, third order 1.0516e-03 |
| lens aperture | h / f = 0.03981 | f / s' - 1 = 2.6545e-03, third order 2.6415e-03 |
| lens aperture | h / f = 0.06310 | f / s' - 1 = 6.7177e-03, third order 6.6351e-03 |
| lens aperture | h / f = 0.10000 | f / s' - 1 = 1.7199e-02, third order 1.6667e-02 |
| lens aperture | h / f = 0.15849 | f / s' - 1 = 4.5414e-02, third order 4.1865e-02 |
| lens aperture | h / f = 0.25119 | f / s' - 1 = 1.3135e-01, third order 1.0516e-01 |
| rlc resonance | R = 2 ohm | current peak at 9999.9999 rad/s, half power at 9900.500 and 10100.500, omega0 / width = 49.999999; capacitor peak at 9999.000 |
| rlc resonance | R = 10 ohm | current peak at 9999.9999 rad/s, half power at 9512.492 and 10512.492, omega0 / width = 10.000000; capacitor peak at 9974.969 |
| rlc resonance | R = 50 ohm | current peak at 9999.9999 rad/s, half power at 7807.764 and 12807.764, omega0 / width = 2.000000; capacitor peak at 9354.143 |
| rlc ringing | R = 2 ohm | omega = 9999.49991 rad/s, decay rate 99.999998 1/s |
| rlc ringing | R = 10 ohm | omega = 9987.49210 rad/s, decay rate 499.999982 1/s |
| rlc ringing | R = 50 ohm | omega = 9682.45834 rad/s, decay rate 2499.999923 1/s |
| induction flux | magnet in the ring | on the axis 15.707963 uWb, 8 mm beside it 17.927876 uWb |
| induction flux | tilted magnet on a slanting path | EMF 0.187169891 mV from the flux, 0.187169891 mV from the force |
| induction pulse | 0.5 m/s | peak 0.337191 mV at 10.0 mm, area up to 200 mm 15.692488 uWb |
| induction pulse | 1 m/s | peak 0.674382 mV at 10.0 mm, area up to 200 mm 15.692488 uWb |
| induction pulse | 2 m/s | peak 1.348764 mV at 10.0 mm, area up to 200 mm 15.692488 uWb |
| induction fall | after 100 ms | 0.145554 m/s, 12.4106 mm; lost height 0.4565532 mJ = heat 0.4168297 mJ + motion 0.0397236 mJ |
| induction fall | copper tube | k = 0.252440 kg/s from rings of 2 mm, 0.252440 from the formula; terminal speed 0.145728 m/s, time constant 14.8550 ms |
| induction rings | rings of 1 mm up to 30 mm | together 36.78186 mN of the weight 36.78750 mN, 0.8695 of it within one radius |
| particle circles | proton, 100 km/s, 0.1 T, 1000 steps per turn | radius 10.439736 mm (m v / q B = 10.439685), period 0.6559469 us (0.6559447) |
| particle circles | proton, 200 km/s, 0.1 T, 1000 steps per turn | radius 20.879473 mm (m v / q B = 20.879370), period 0.6559469 us (0.6559447) |
| particle circles | proton, 300 km/s, 0.1 T, 1000 steps per turn | radius 31.319209 mm (m v / q B = 31.319055), period 0.6559469 us (0.6559447) |
| particle steps | 6 steps per turn | period too long by 8.5521e-02 |
| particle steps | 10 steps per turn | period too long by 3.2075e-02 |
| particle steps | 18 steps per turn | period too long by 1.0073e-02 |
| particle steps | 32 steps per turn | period too long by 3.2045e-03 |
| particle steps | 56 steps per turn | period too long by 1.0482e-03 |
| particle steps | 100 steps per turn | period too long by 3.2890e-04 |
| particle steps | 178 steps per turn | period too long by 1.0383e-04 |
| particle steps | 316 steps per turn | period too long by 3.2945e-05 |
| particle steps | 562 steps per turn | period too long by 1.0416e-05 |
| particle drift | proton from rest, E = 20 kV/m, B = 0.1 T | mean velocity (200.000000, 0.000000) km/s |
| particle drift | proton from 300 km/s, E = 20 kV/m, B = 0.1 T | mean velocity (200.000000, 0.000000) km/s |
| particle drift | proton from 500 km/s, E = 20 kV/m, B = 0.1 T | mean velocity (200.000000, 0.000000) km/s |
| particle gradient | r / l = 0.003 | drift -300.0003 m/s, 1.000001 of v r / 2 l |
| particle gradient | r / l = 0.010 | drift -1000.0125 m/s, 1.000012 of v r / 2 l |
| particle gradient | r / l = 0.030 | drift -3000.3368 m/s, 1.000112 of v r / 2 l |
| particle gradient | r / l = 0.100 | drift -10012.5546 m/s, 1.001255 of v r / 2 l |
| particle gradient | r / l = 0.300 | drift -30353.5712 m/s, 1.011786 of v r / 2 l |
| strings modes | n = 1 | measured 109.987747 Hz at C = 1, 109.987532 Hz at C = 0.9 (200 segments), n v / 2 L = 109.987747 Hz |
| strings modes | n = 2 | measured 219.975493 Hz at C = 1, 219.973775 Hz at C = 0.9 (200 segments), n v / 2 L = 219.975493 Hz |
| strings modes | n = 3 | measured 329.963241 Hz at C = 1, 329.957439 Hz at C = 0.9 (200 segments), n v / 2 L = 329.963240 Hz |
| strings modes | n = 4 | measured 439.950986 Hz at C = 1, 439.937228 Hz at C = 0.9 (200 segments), n v / 2 L = 439.950986 Hz |
| strings dispersion | C = 0.20, 10 points per wavelength | too low by 1.5741e-02 (formula 1.5741e-02) |
| strings dispersion | C = 0.20, 20 points per wavelength | too low by 3.9447e-03 (formula 3.9447e-03) |
| strings dispersion | C = 0.20, 40 points per wavelength | too low by 9.8677e-04 (formula 9.8677e-04) |
| strings dispersion | C = 0.20, 80 points per wavelength | too low by 2.4673e-04 (formula 2.4673e-04) |
| strings dispersion | C = 0.20, 160 points per wavelength | too low by 6.1684e-05 (formula 6.1684e-05) |
| strings dispersion | C = 0.20, 320 points per wavelength | too low by 1.5421e-05 (formula 1.5421e-05) |
| strings dispersion | C = 0.70, 10 points per wavelength | too low by 8.5319e-03 (formula 8.5314e-03) |
| strings dispersion | C = 0.70, 20 points per wavelength | too low by 2.1060e-03 (formula 2.1061e-03) |
| strings dispersion | C = 0.70, 40 points per wavelength | too low by 5.2487e-04 (formula 5.2487e-04) |
| strings dispersion | C = 0.70, 80 points per wavelength | too low by 1.3111e-04 (formula 1.3112e-04) |
| strings dispersion | C = 0.70, 160 points per wavelength | too low by 3.2772e-05 (formula 3.2772e-05) |
| strings dispersion | C = 0.70, 320 points per wavelength | too low by 8.1927e-06 (formula 8.1927e-06) |
| strings dispersion | C = 0.95, 10 points per wavelength | too low by 1.6644e-03 (formula 1.6622e-03) |
| strings dispersion | C = 0.95, 20 points per wavelength | too low by 4.0419e-04 (formula 4.0451e-04) |
| strings dispersion | C = 0.95, 40 points per wavelength | too low by 1.0048e-04 (formula 1.0046e-04) |
| strings dispersion | C = 0.95, 80 points per wavelength | too low by 2.5074e-05 (formula 2.5073e-05) |
| strings dispersion | C = 0.95, 160 points per wavelength | too low by 6.2653e-06 (formula 6.2657e-06) |
| strings dispersion | C = 0.95, 320 points per wavelength | too low by 1.5663e-06 (formula 1.5663e-06) |
| strings spectrum | mode 1 | measured 0.7642129, formula 0.7642122 |
| strings spectrum | mode 2 | measured 0.2701907, formula 0.2701898 |
| strings spectrum | mode 3 | measured 0.0849131, formula 0.0849125 |
| strings spectrum | mode 4 | measured 0.0000000, formula 0.0000000 |
| strings spectrum | mode 5 | measured 0.0305691, formula 0.0305685 |
| strings spectrum | mode 6 | measured 0.0300220, formula 0.0300211 |
| strings spectrum | mode 7 | measured 0.0155968, formula 0.0155962 |
| strings spectrum | mode 8 | measured 0.0000000, formula 0.0000000 |
| strings spectrum | mode 9 | measured 0.0094353, formula 0.0094347 |
| strings spectrum | mode 10 | measured 0.0108085, formula 0.0108076 |
| strings spectrum | mode 11 | measured 0.0063164, formula 0.0063158 |
| strings spectrum | mode 12 | measured 0.0000000, formula 0.0000000 |
| strings beats | 109.9877 Hz and 110.5363 Hz | measured 1.822611 s, from the difference 1.822919 s |
| strings beats | 109.9877 Hz and 111.6254 Hz | measured 0.610557 s, from the difference 0.610640 s |
| strings beats | 109.9877 Hz and 104.3435 Hz | measured 0.177092 s, from the difference 0.177173 s |
