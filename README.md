# Design and implementation of a post-quantum cryptosystem

Minor thesis, Master of Networks and Security, Monash University, 2016.
Malek Mhedhebi, supervised by Dr Phu Le.

> [!WARNING]
> **This is archived work, kept for reference only.** The scheme it studies, SIDH (and its NIST candidate SIKE), was broken in 2022 by a classical attack.

The thesis measures how long it takes to generate a supersingular elliptic curve during SIDH's parameter-generation phase, for primes of the form p = 2^eA · 3^eB · f ± 1. Based on the results, it suggests that primes with p ≡ 3 (mod 4) give faster curve construction.

## Contents

- `thesis/Mhedhebi-2016-minor-thesis.pdf`: the public copy of the thesis. I removed the signature and the figures reproduced from other works, and fixed two broken cross-references.
- `code/superExperiment.c`: the experiment from Appendix 9.3, unchanged apart from whitespace.

To build the code (requires `libgmp-dev`):

```sh
gcc code/superExperiment.c -o superExperiment -lm -lgmp
```

When I re-ran it in 2026, it reproduced the primes, curves and timings of Table 5-1. The run takes about four minutes.

## Looking back from 2026

### SIDH is broken

In July 2022, [Castryck and Decru](https://eprint.iacr.org/2022/975) recovered a SIKEp434 key in about an hour on a single CPU core, without a quantum computer. [Robert](https://eprint.iacr.org/2022/1038) then showed that SIDH can be broken in polynomial time even with a random starting curve, so no choice of parameters from this thesis would help.

Isogeny-based cryptography continues in schemes that don't reveal torsion-point images. One of them, SQIsign, is now a round-3 candidate in NIST's additional signatures process.

### The thesis itself

I've left the thesis and code as submitted. With hindsight, some of the analysis doesn't hold up, notably the forward-secrecy section and the interpretation of the timing results. The code is research-grade, not production quality.

### Takeaways

- **Design for crypto agility.** SIKE went from NIST round-4 candidate to broken within weeks.
- **Use hybrid key exchange during the transition.** Google and Cloudflare's 2019 TLS experiment paired SIKE with X25519, so a break in SIKE alone would not have exposed traffic.
- **Prefer standardised algorithms**, such as ML-KEM ([FIPS 203](https://csrc.nist.gov/pubs/fips/203/final)), used through vetted libraries.

## Citation

```bibtex
@mastersthesis{mhedhebi2016pqc,
  author = {Malek Mhedhebi},
  title  = {Design and implementation of a post-quantum cryptosystem},
  school = {Monash University, Faculty of Information Technology},
  type   = {Minor thesis, Master of Networks and Security},
  year   = {2016}
}
```

## License

The thesis text and my own figures are licensed under [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/). The code is licensed under MIT (see `LICENSE`). Works cited in the thesis remain under their own terms.
