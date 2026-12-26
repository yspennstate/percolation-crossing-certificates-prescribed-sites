# Certificates for the critical percolation crossing in a prescribed set of sites

Zenodo: [doi:10.5281/zenodo.24958628](https://doi.org/10.5281/zenodo.24958628) (all versions).

Yitzchak Shmalo

In critical site percolation on the n x n Hex rhombus of the triangular lattice, let P_n(m) be the largest probability, over fixed sets S of at most m sites, that the colours on S already decide whether there is a black left-right crossing. We prove that c exp(-C n^2/m) <= P_n(m) <= C exp(-c n^2/m) for n <= m <= n^2, with absolute constants c, C > 0. Consequently, an exact algorithm whose query sequence always follows one of K query orders fixed in advance has expected cost at least c n^2/(1 + log K), and every exact algorithm satisfies H(J|R) >= c n^2 E[1/|J|] - C, where J is its set of queried sites and R its private randomness. These bounds limit how an algorithm with fewer than order n^2 queries must adapt; the optimal exponent for unrestricted algorithms, known to lie in [3/2, 7/4], remains open. We also compute the optimal expected query cost on rhombi of side 2, 3 and 4 and find that the most-pivotal rule is not optimal for side 3 and 4.

`main.tex` and [`main.pdf`](main.pdf) are the paper. `code/exact.cpp` computes the exact minimum expected query cost and the most-pivotal costs of Section 5 (compile with `g++ -O3 -std=c++20`, run with width and height as arguments); `data/rhombusN.txt` are its outputs for N = 2, 3, 4. The N = 4 run visits 3^16 states and needs about 700 MB of memory.

`code/rth.c` checks the random-turn Hex statement of Section 5: an exhaustive recursion over all partial colourings that computes the optimal cost, the most-pivotal rule with both extreme tie-breaks, and the expected length of optimally played random-turn Hex when each player may break ties differently (compile with `gcc -O2 -o rth code/rth.c`, run `./rth n` for n = 2, 3, 4; n = 4 needs about 1 GB). Its output is `data/rth_output.txt`.
