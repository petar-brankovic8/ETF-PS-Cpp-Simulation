# Monitor Repair Simulation – Statistical Estimation Project

**Probability and Statistics** course project, at **School of Electrical Engineering, University of Belgrade** simulating a monitor repair process and performing statistical inference on simulated data.

The goal of the assignment was to estimate an unknown parameter of a binomial distribution, compute the corresponding probability of a specific event, and construct approximate confidence intervals using the Moivre–Laplace (normal) approximation.


## Project Objective

A repair service receives **3 monitors**, and each monitor is independently repaired with probability **p**.
We are interested in the probability of the event:

**A = "Exactly 2 out of 3 monitors are repaired"**

```
P(A) = C(3,2) * p^2 * (1-p)
```

The known (true) value in the simulation is:
```
p = 0.9
```
The tasks include:
- Simulate multiple samples (series) of 3 repair attempts
- Estimate parameter p using Maximum Likelihood Estimation (MLE)
- Estimate P(A) using the estimated parameter
- Construct an approximate 95% confidence interval for p
- Construct the corresponding confidence interval for P(A)
- Compare estimated and theoretical values

## Statistical Background
### 1. Model
Each series consists of 3 independent Bernoulli trials:
```
Xᵢ ~ Bin(3, p)
```

### 2. MLE Estimator
```
p̂ = (Σ Xᵢ) / (3n)
```

### 3. Approximate 95% Confidence Interval for p
```
p̂ ± 1.96 * sqrt(p̂(1 - p̂) / (3n))
```

### 4. Confidence Interval for P(A)
Using:
```
P(A) = g(p) = 3p²(1-p)
g'(p) = 6p - 9p²
```
Then apply endpoint mapping or delta method.

## Implementation
The program is written in **C++** and includes:
- Random number simulation (mt19937 + bernoulli_distribution)
- MLE calculation
- Confidence interval construction
- Evaluation of the accuracy of estimates

See full implementation in:
[main.cpp](main.cpp)

## Results Summary
- MLE estimates converge to the true parameter as sample size increases.
- Confidence intervals shrink with larger n.
- True value P(A) consistently falls within the estimated intervals.

Theoretical value:
```
P(A) = 3 * 0.9² * 0.1 = 0.243
```


## Presentation
A detailed explanation of the project is provided in:
[Solution Presentation.pptx](Solution%20Presentation.pptx)