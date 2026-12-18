# Opposite green crossings: a finite bound and a locality obstruction

**PC-90261: Xinglang Zhang and Zhiqing Cui**

## 1. Statements

Use Wei's open box [1, Conjecture 1] in the finite formulation of [2]. Put $m=2n-1$. Let $U,V$ be independent simple random walks of length $m$ starting at zero, with heights measured away from the horizontal line. For either walk $W$, gaps $i<j$ are joined if
$$
 W_i=W_j,\qquad W_t>W_i\quad(i<t<j).
$$
Use both walks on the same gaps $0,\ldots,m$. Edges preserve gap parity; even gaps are green and odd ones orange. Left (right) contacts are strict prefix (suffix) minima, tested against **all** times. A component may touch two named boundaries at the same gap.

Write $A,B$ for green crossings from upper left to lower right and lower left to upper right, respectively; $O$ is the upper-left to lower-right **orange** crossing. Set $p_n=\Pr(A\cap B)$.

**Finite result.** We obtain
$$
 p_1=1/4,\qquad p_n<0.249963\quad(2\le n\le1331). \tag{1}
$$
This is a rigorous computer-assisted partial result. The sufficient event used here has probability below $1/4$ at $n=1332$; no failure of the conjecture is asserted.

**Locality result.** Let $R$ be any positive integer depending on $m$, with $R=o(m)$. The probability of a green upper-left contact and a green lower-right contact at distance at most $R$, **without requiring connectivity**, is
$$
 \frac{\pi+o(1)}{\log(m/R)}. \tag{2}
$$
The same asymptotic holds even if both minima are allowed to be weak and there is no parity requirement. Thus, conditional on $A$, the probability that even one such crossing has endpoints within $R$ is at most $(2\pi+o(1))/\log(m/R)$. This concerns distances along the walk, not graph distances. In particular a method requiring even one such local connection, anywhere and with arbitrary adaptive choice of sublinear windows of maximum size $R$, cannot prove the desired inequality at every large size merely by lower bounding $\Pr(A\cap O)$ by the probability of that certificate.


The earlier proposal [2] proved the quarter bound through 736 using a mark at a time which is simultaneously a weak prefix minimum of $U$ and weak suffix minimum of $V$. Its asymptotic concerned hits at a **common** time. Here a block can certify a connection using several edges and different contact times. Section 5 controls the larger event of arbitrary close contacts even when the separation allowed grows with $m$.

## 2. Geometry and reflected coordinates

We use the complementary crossing rule and symmetry of [1, Eq. (2.2); 2, paths.md; 3, Proposition 2.1]:
$$
 O=B^c,\qquad \Pr(A)=1/2,\qquad p_n=1/2-\Pr(A\cap O). \tag{3}
$$
To recall why it applies, match each up step with its first return down, drawing the two noncrossing arc families on opposite sides, with unmatched downs led to the left and unmatched ups to the right. The faces in a half meet exactly the gap blocks connected by the walk edges: a nonnegative bridge splits at successive returns into the specified excursions. Gluing the two halves gives the components above. Moving along the left boundary meets gap 0 and the gaps just after unmatched downs, precisely the strict prefix records, and the corresponding right list uses unmatched ups and gap $m$.

The strands connecting upper to lower rim occur in the same order on both rims. Between consecutive such strands, including the extreme strips, exactly one face joins the two rims: same-rim arcs cut off caps and internal loops do not split the spanning face. The strip colors alternate starting at green. If $a,b$ count through ends before the left/right cuts on the two rims, respectively, $B$ holds just when $[a,b]$ contains an even integer, and $O$ just when $[b,a]$ contains an odd integer (reversed intervals are empty). This gives complementarity. Reflection of both walks, reversing time and recentering, swaps colors and diagonals. Reflection and exchange of the walks give the half probability and handle the opposite choice of the color of the first gap.

Introduce
$$
 X_i=U_i-\min_{j\le i}U_j,\qquad Y_i=V_i-\min_{j\ge i}V_j.
$$
A weak contact is just a zero. Weak and strict tests give the same **global contacting components**: at a weak prefix record go back to the first visit at its height, along successive return edges, and analogously go forward for a suffix record. The earlier or later visit need not be inside a block.

The $X$ chain starts at zero; $Y$ independently starts at zero in reversed time. Both have transition matrix $P$ on the nonnegative integers: probability $1/2$ to each neighbor, with a step from zero to $-1$ replaced by a loop at zero. In a forward scan the pair paths have product weights with transfer $T=P\otimes P$ because $P$ is symmetric, with initial row $\alpha(x,y)=\mathbf1_{x=0}$ and final column $\beta(x,y)=\mathbf1_{y=0}$. These are weights, not normalized endpoint laws, and $\alpha T^m\beta=1$. Every allowed step of each coordinate, including the loop, determines its underlying sign.


## 3. A certificate within blocks

Partition the $m$ steps into blocks of 14, followed by one block of odd length $r$ from 1 through 13. A block contains both endpoint gaps, so consecutive blocks share one gap. Starting times are even. In each block take the components of the walk edges entirely within it. A hit of color $c$ means that one such component of parity $c$ contains a zero of $X$ and a zero of $Y$. Write $J_m$ for the probability of hits of **both** colors somewhere, possibly in different blocks. Then $J_m\le\Pr(A\cap O)$. Restricting to internal edges can lose a certificate but never creates a false one.

### Computing the block transfer

For any length $r$ used, take a noncrossing partial matching on the $r$ steps, with no free end enclosed by an arc. If it has $p$ free ends in order, precisely $p+1$ sign words give that matching. Matched pairs force their signs; free signs are a string of $i$ downs followed by $p-i$ ups, $0\le i\le p$. A free up preceding a free down would contradict the stack rule; conversely these choices all work because the intervening matched words are balanced. Thus one enumerates the matchings once by taking only nonnegative prefixes ending with all free signs up.

Call gap 0 slot 0 and the gap after free end $t$ slot $t$, $1\le t\le p$. These have the parity of $t$ because the intervening words have even length. The gap before the next free end (or the last gap) lies in the same local component as this slot.

Take upper and lower patterns with $p,q$ free ends and cuts $i,j$ respectively. Let $x$ be the initial $X$ and $y$ the terminal $Y$ of the block.


- There can be a hit only if $0\le x\le i$ and $0\le y\le q-j$. In this range the state transition is $(x,j)\to(p-i,y)$. The free downs use up the initial height, the remaining unmatched ups give the terminal height; use the reversed argument below.
- The locally incident components with global weak left contacts above are exactly the components of slots $[x,i]$. The upper local record heights are $0,-1,\ldots,-i$ and a record must descend at least $x$. Repeated visits to the current record give the same local component. Below, the corresponding right slots are $[j,q-y]$.
- Count the transition once for green if the two slot lists meet a common green component, analogously for orange, and once for the union if either occurs. In particular several contacts in one component do not multiply a hit.

Divide these counts by $4^r$ to obtain the three kernels $S_r^c$ for green, orange and their union. They vanish outside coordinate values $0,\ldots,r$. The local matching does not depend on unmatched steps outside the block: each matched edge is characterized solely by its intervening steps. Given $x$ and $y$ and both sign words the path is unique by running the upper process forward and the lower backward. Each path has weight $4^{-r}$.


## 4. Rigorous finite computation

Let $N_c$ be the probability of no hit of type $c$ in any block. Thus
$$
 N_c=\alpha\left(\prod_{\text{blocks in order}} (T^r-S_r^c)\right)\beta,
 \qquad J_m=1-N_{\rm green}-N_{\rm orange}+N_{\rm union}. \tag{4}
$$
The product uses **nonnegative** kernels with all column sums at most one. The union here is within a single block. Formula (4) counts hits anywhere, without an independence assumption for neighboring blocks.

The calculation in blocks.hpp builds the tables by merging gap labels. For given cuts it scans the available upper slots in reverse, tracking the earliest matching lower slot of each color at or after $j$, and hence the largest allowed $y$. It adds each interval of $y$ by a difference array. verify.cpp propagates (4) as follows.

1. At every seam, including the initial and final times, discard coordinates above 400. During a block keep coordinates through 414, which introduces no further cutoff since each coordinate moves at most one per step.
2. Use integer units $1/D$, $D=2^{59}$. Starting with the stored vector, propagate freely one step at a time by four-neighbor averaging with reflection, rounding **down**. At the block end subtract the removed kernel applied to the same stored starting vector, rounding the amount removed **up**, then clip below at zero. For a possible last block use a copy of the free vector for this subtraction and the final sum over $Y=0$. This tests all odd lengths without using the shortened block when advancing by 14.
3. For each $m$ combine the three integer values by (4) with initial constant $D$, giving $t_m$. Put $e=\lfloor D/10^9\rfloor+1$. The certified interval is
$$
 (t_m-2e)/D\le J_m\le(t_m+e)/D. \tag{5}
$$

### Error and arithmetic

For a fixed time $j$, $X_j$ has the law of the maximum of a length-$j$ simple walk, by reversing its increments. For any $j\le M=2663$, the probability of exceeding 400 is at most $\exp(-400^2/(2M))$. Indeed use the exponential submartingale maximal bound and $\cosh t\le e^{t^2/2}$, choosing $t=400/M$. Apply the same bound to $Y$ in its own direction. Even taking every time, the total probability lost to truncation is at most
$$
 2(M+1)e^{-400^2/(2M)}<5328(10/27)^{30}<7\cdot10^{-10}.
$$

On the truncated grid, first compare one rounded block with its exact action on the **same** rounded input. It underestimates by at most $(r+1)/D$ in maximum norm, since free propagation is a contraction, there are $r$ free roundings, and the subtraction costs at most one more unit. Clipping preserves this bound because the exact difference is nonnegative. Errors inherited from previous blocks do not grow: the exact difference kernel is nonnegative and column-substochastic. Summing at most 401 final entries adds an error of at most $401\cdot2M/D<4\cdot10^{-12}$ per avoidance probability. This proves the one-sided error bound used in (5).

Stored values are at most $D$; sums of four fit in signed 64 bits. For each length $r$, at most $4^r$ word pairs contribute for fixed boundary data. Difference-array entries have at most $4^r$ additions and $4^r$ subtractions for each cell and color, since fixing the indices fixes the cut counts once the patterns are specified. The weighted block subtraction uses signed 128-bit sums bounded before rounding by $15^2 D\,4^{14}$. Its rounded value fits in 64 bits (column sum at most one). The final sums and scaled comparisons use 128 bits where needed.

### Output

| Quantity | Integer numerator with denominator $2^{59}$ |
|---|---:|
| Smallest lower bound in (5), $2\le n\le1331$, attained at 1326 | 144136772010949560 |
| Upper bound in (5) at $n=1332$ | 144114699902115625 |

The first exceeds $0.250037$ after division, so (3) gives (1). At $n=1$ both single steps must be positive for both green crossings. The second row certifies a limitation of the chosen sufficient event only.

The separate program strips.cpp constructs all the same block counts using black connections rather than gap merges. Slots on each rim covered by a same-rim cap cannot meet the opposite rim. In the remaining ordered slots the strip index increases by one across a through end and is unchanged across an entire cap. The two tables agree in all 125441 rows. The optional numerical check renewal.py decomposes by first hit, without cutting off the heights. It gives a minimum of approximately 0.25003744416 on $2\le n\le1331$ and about 0.24999915215 at 1332. Only the integer verification and error estimates enter (1).


## 5. How close can the two contacts be?

Put $s=R$, $N=m/s\to\infty$, and use the reflected coordinates of Section 2. For the upper bound in (2) cover all pairs at distance at most $s$ by windows of length $2s$ starting at multiples of $s$. In such a window require a zero of each coordinate, at possibly different times. Truncate the last windows to the available time interval.

For the lower bound use windows starting at multiples of $2s$, of length
$$
 h=2\lfloor s/2\rfloor+2 .
$$
Require an $X$ loop at zero ending at one of the even offsets $2,4,\ldots,h-2$ and a $Y$ loop at zero **starting** at one of these offsets in forward time. For $s=1$ use instead length 4 with sole offset 2. These are strict records in the respective directions. The offsets differ by at most $s$, so a successful window suffices. In both families the stride $a$ is comparable to $s$, and the window length is at most $4s$. We prove that the probability of any hit has the same leading term for both families.


### Ingredients

Write $p_t(x,y)=P^t(x,y)$ in this section only and let $b_t(z)$ be the unrestricted walk's mass at $z$ from zero. Reflection about $-1/2$ gives
$$
 p_t(x,y)=b_t(y-x)+b_t(y+x+1).
$$
This also follows by checking the initial condition and one step including zero. The two arguments have opposite parities, so only one term contributes. Hence $p_t(x,y)\le C/\sqrt{t+1}$, and uniformly when $x+y=o(\sqrt t)$, Stirling gives
$$
 p_t(x,y)\sim c/\sqrt t,\qquad c=\sqrt{2/\pi}. \tag{6}
$$

Let $K_X,K_Y$ be the respective single-coordinate window transfers retaining just the prescribed local condition, both written in forward time (transpose the reversed-time kernel for $Y$). Write $D_i=\sum_{x,y} K_i(x,y)$ for $i=X,Y$ and $D_*=D_XD_Y$. Then
$$
 D_X,D_Y\asymp\sqrt s,\qquad
 \sum_{\max(x,y)>A\sqrt s}K_i(x,y)\le C\sqrt s\,e^{-c_0 A^2}
 \quad(A\ge1). \tag{7}
$$
Indeed from $x$ a hit requires reaching zero within $4s$ steps, of probability at most $e^{-x^2/(8s)}$ by the maximum estimate. Time reversal gives the column bound as well. Conversely from any $x\le\sqrt s$ there is a probability bounded below to reach zero by time $\lfloor s/2\rfloor$ for large $s$, by the unrestricted walk's lower tail at that time (or Stirling summed over a fixed interval in units of $\sqrt s$). Two further loops suffice to place one at a required parity, at cost $1/4$. Starting at zero covers the finitely many small $s$ with a smaller constant. This argument applies in the reversed direction to $Y$ since the even offset list is invariant under reflection. In particular $D_*/a$ stays between positive constants.

### First and second moments of the count

Let $H$ count successful full windows with start $t$ and remaining length $l=m-t-h$ both at least $s(\log N)^6$. A discarded window, including a shortened one, has probability bounded by
$$
 C\min(1,\sqrt{s/(t+1)})\min(1,\sqrt{s/(l+1)})
$$
by (6)–(7) and independence, taking the actual remaining length. The total discarded probability is $O((\log N)^3/\sqrt N)=o(1/\log N)$.

For a retained window the hit probability is
$$
 \sum_{x,y,z,w}p_t(0,x)K_X(x,z)K_Y(y,w)p_l(w,0)
   =(1+o(1))\frac{c^2D_*}{\sqrt{tl}}. \tag{8}
$$
To see uniformity, restrict window states to at most $\sqrt s\log N$ and use (6); use (7) with the global heat kernel upper bound outside. The sum of $1/\sqrt{tl}$ over the start grid is $(\pi+o(1))/a$ by the arcsine integral, since $h/m\to0$ and the trimmed boundary fractions tend to zero. Thus
$$
 \mathbb E H=(2+o(1))D_*/a. \tag{9}
$$
Moreover $\mathbb E H^2=O(\log N)$. For two disjoint windows separated by a gap $g\ge s$, use the unrestricted heat kernel between their respective end and start, in both coordinates. By (7) the joint probability is at most
$$
 \frac{C D_*^2}{\sqrt{t l'}\,g}
$$
where $t$ is the first start and $l'$ the remaining length after the second window. At a fixed separation the sum of $1/\sqrt{t l'}$ is $O(1/a)$, by splitting at the midpoint of the available start interval and summing inverse square roots. The reciprocal gaps sum to $O((\log N)/a)$. Closer pairs, including overlaps, have bounded multiplicity per first window, so (9) suffices.

### Conditioning on the first retained hit

Call a first hit good if the remaining length $T$ after it is at least $m/(\log N)^6$ and its terminal state $(x,y)$ has both coordinates at most $\sqrt s\log N$. The probability of a bad first hit is $O((\log N)^{-3})+O(e^{-c_1\log^2 N})$: sum (8) in the short suffix or use (7) in (8). By Cauchy–Schwarz and the second moment bound, bad first hits contribute $o(1)$ to $\mathbb E H$.


Given a good first hit, including its time and terminal state, the future uses the free $X$ chain and the $Y$ chain bridged to zero in $T$ steps. Indeed absence of earlier hits is measurable up to the end of this window, even when windows overlap, and the claim follows by factorization of the pair weights. For a later retained window with intervening gap $g\ge0$ put $l'=T-g-h$. Its conditional probability is
$$
 \left[\sum_{u,v}p_g(x,u)K_X(u,v)\right]
 \left[\frac{\sum_{u,v}p_g(y,u)K_Y(u,v)p_{l'}(v,0)}{p_T(y,0)}\right]. \tag{10}
$$
By (6) the denominator is uniformly asymptotic to $c/\sqrt T$. For
$$
 s(\log N)^6\le g\le T/(\log N)^2
$$
all such grid windows are retained for large $N$, and $l'/T\to1$ uniformly. By (6)–(7), (10) is $(1+o(1))c^2D_*/g$. The gap progression has step $a$, with a bounded shift in units of $a$ since $h=O(s)$. Its reciprocal sum in this range is $(\log N+O(\log\log N))/a$ since $T\ge m/(\log N)^6$.


Outside this range, overlaps and $0\le g<s$ cost $O(1)$ in total by bounded multiplicity. For $g\ge s$ the general bound from (10) is
$$
 C\frac{D_*}{g}\sqrt{T/l'} .
$$
The ranges from $s$ up to $s(\log N)^6$ and from $T/(\log N)^2$ to $T/2$ cost $O(\log\log N)$ by harmonic summation. Above $T/2$ sum $1/\sqrt{l'}$ on the grid, giving total $O(D_*/a)=O(1)$. Including the first hit itself, we have uniformly on good first-hit data
$$
 \mathbb E[H\mid\text{first-hit data}]
   =(1+o(1))\frac{2D_*}{\pi a}\log N.
$$
Comparing with (9) and using both bounds on bad first hits gives $\Pr(H>0)\sim\pi/\log N$. The discarded boundary windows do not change this. The lower and upper events sandwich both contact probabilities claimed in (2), finishing the proof.

For the particular 14-step certificate, its probability is itself asymptotic to $\pi/\log m$: it is bounded above by the weak event with $R=14$, and below by the probability of simultaneous weak records of both parities at possibly different times, as computed in [2, contacts.md]. This does not give the asymptotic of $p_n$.


## 6. One obstruction to a conditional proof

A different approach to (1) might try to average over the lower matching at a fixed number of its free ends, leaving the upper pattern fixed up to reflection. This stronger inequality fails. For $m=13$ take the upper internal pairs on positions $1,\ldots,13$ to be
$$
 (1,2),(3,4),(5,6),(9,10),(11,12)
$$
or their horizontal reflection, with equal probabilities. Choose the upper cut uniformly. Condition the lower word to have three free ends, without restricting the cut. There are $\binom{13}5-\binom{13}4=572$ lower patterns by the ballot count, hence 2288 lower words. The resulting counts of pairs of words are
$$
\begin{array}{c|rr}
 &B&B^c\\\hline
 A&4684&4468\\
 A^c&4468&4684
\end{array}
$$
by direct enumeration (conditional.py). Each marginal is $1/2$ but the joint probability is $1171/4576>1/4$. Dropping the conditioning on the number of lower ends, with the same two upper patterns, gives $7347/32768<1/4$. This example concerns conditioning only, not the unconditioned conjecture.

## References

1. D. J. Wei, [Uniform meandric systems as percolation on planar maps: conjectures and a numerical study](https://arxiv.org/pdf/2610.03730v1), §§2–3, Eq. (2.2), Conjecture 1 and Table 1.
2. X. Zhang and Z. Cui, [Physics Commons PC-90261, proposal #2551](https://github.com/OpenRSI-Foundation/physics-commons/issues/2551), [pinned materials](https://github.com/DelicateNorman/pc-open-questions-20261216/tree/d22dcec58188111c482c8c6f25a3437a97d535db/meander), especially paths.md and contacts.md.
3. J. Borga, E. Gwynne and M. Park, [On the geometry of uniform meandric systems](https://arxiv.org/pdf/2212.00534v2), §2.4, Proposition 2.1.
