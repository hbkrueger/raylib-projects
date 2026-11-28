# raylib Projects

A collection of my personal projects using the raylib graphics library.

## sand_sim

My first project: a falling particle simulator. Click and hold the mouse button to drop grains of sand and watch them collect at the bottom.

## fourier
A visualization of the Fourier Series. The signals are currently set to a square and triangle wave using the following series approximations:

#### Square Wave:
$$
\frac{4}{\pi}\sum_{i=0}^{a} \;\frac{sin(n\theta)}{n}, \quad  n=2i+1
$$

#### Triangle Wave:
$$
\frac{8}{\pi^2}\;\sum_{i=0}^{a}  \frac{sin(n\theta)}{n^2}, \quad n=2i+1
$$
Where $a\in[1,25]$ is the number of harmonics in the approximation.

## movement_sim

A visualization of one-dimensional elastic collisions. The final velocities of two bodies after a collision, $v_{1_f}$ and $v_{2_f}$, are calculated using the following:

$$
v_{1_f}=v_{1_i} \space\frac{m_1 - m_2}{m_1+m_2} \space+\space v_{2_i}\space\frac{2m_2}{m_1+m_2}
$$
$$
v_{2_f}=v_{1_i} \space\frac{2m_1}{m_1+m_2} \space+\space v_{2_i}\space\frac{m_2-m_1}{m_1+m_2}
$$

Where $v_{1_i}$ and $v_{2_i}$ are the initial velocities and $m_1$ and $m_2$ are the respective masses.

## orbit

A visualization of planetary orbits. Upon execution, you will be prompted to enter either `[1]` or `[2]`. Choosing `[1]` will select the 3 Body Problem, a simulation of an orbit of three celestial bodies. Choosing `[2]` will select the Solar System, a simulation of our solar system's planetary orbits.

At the moment, the mass scalar in `world.h` and time scalar in `body.h` need to be updated according to what simulation has been chosen:

- For the 3 Body Problem, set `const double m_scalar = 4.5e9` in `world.h`, and `float dt = GetFrameTime() * 2000000` in `body.h`.

- For the Solar System, set `const double m_scalar = 20000000` in `world.h`, and `float dt = GetFrameTime() * 1000` in `body.h`.

This second update will make the 3 Body Problem and Solar System run at 2,000,000x and 1000x real-time speed, respectively.

The movement of the bodies is governed by the vector form of Newton's Law of Universal Gravitation:

$$
\mathbf{F}_{21} = -G\frac{m_1m_2}{|\mathbf{r}_{21}|^3}\mathbf{r}_{21}
$$

where
- $\mathbf{F}_{21}$ is the force applied on body 2 exerted by body 1
- $G$ is the gravitational constant
- $m_1$ and $m_2$ are the respective masses of bodies 1 and 2
- $\mathbf{r}_{21}=r_2-r_1$ is the displacement vector between bodies 1 and 2 

### Note:
**movement_sim** and **orbit** use a custom `Vector_2D` header I created that allows for operations on 2-dimensional vectors.





