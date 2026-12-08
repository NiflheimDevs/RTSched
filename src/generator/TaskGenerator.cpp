#include "generator/TaskGenerator.hpp"

#include <cmath>
#include "generator/Periods.hpp"
#include "generator/UUniFast.hpp"
#include "util/Random.hpp"
#include "analysis/Schedulability.hpp"
namespace rts{

//The function moved to Task file
/*
double totalU(const std::vector<Task>& tasks){
    double u = 0.0;
    //without & it copies and wont refrence it
    for (auto& t : tasks) u += t.utilization();
    return u;
}
*/

//Nudging Ci so we can be within the tolerance range
void correctU(std::vector<Task>& tasks, double target, double tol){
    for(int step=0; step < 1000; step++){
        double err = totalUtilization(tasks) - target;
        if(std::fabs(err) <= tol) 
            return; //nigga its floating absolute
        
        int best = -1;
        double bestErr = std::fabs(err);
        //`int i` wont work cause task.size() is unsigned dummy
        for(size_t i=0; i < tasks.size(); i++){
            double change = 1.0 / tasks[i].period;
            double newErr;
            if(err > 0 && tasks[i].wcet > 1)
                newErr = std::fabs(err - change);
            else if(err < 0 && tasks[i].wcet < tasks[i].period)
                newErr = std::fabs(err+change);
            else
                continue;
            
            if(newErr < bestErr){
                bestErr = newErr;
                best = (int)i;
            }
        }
        if(best == -1) return;
        tasks[best].wcet += (err > 0) ? -1 : 1;
    }
}

//dont ask question fully ai written(i only read the comments =])
//btw since ai made it, it had a const which gave error and i had to find it for 5 minute
GenerationResult generateTaskSet(GeneratorConfig& cfg) {
    GenerationResult res;
    Rng rng(cfg.seed);
    std::vector<Tick> cands = periodCandidates(cfg.tMin, cfg.tMax, cfg.hyperBase);
    if (cands.empty()) {
        res.rejections["no period candidates in range"] = 1;
        return res;
    }

    for (int attempt = 1; attempt <= cfg.maxAttempts; ++attempt) {
        res.attempts = attempt;

        // 1. periods
        std::vector<Tick> T = drawPeriods(cfg.n, cands, rng);

        // 2. quick check: even with every C_i = 1, is U already too high?
        double minU = 0.0;
        for (int i = 0; i < cfg.n; ++i) minU += 1.0 / T[i];
        if (minU > cfg.targetU + cfg.tolerance) {
            res.rejections["periods too short (U too high even with C=1)"]++;
            continue;
        }

        // 3. utilizations
        std::vector<double> u = uunifast(cfg.n, cfg.targetU, rng);

        // 4. tasks with C_i = round(U_i * T_i), 1 <= C_i <= T_i, D_i = T_i, O_i = 0
        std::vector<Task> tasks;
        for (int i = 0; i < cfg.n; ++i) {
            Tick C = static_cast<Tick>(std::floor(u[i] * T[i] + 0.5));
            if (C < 1) C = 1;
            if (C > T[i]) C = T[i];
            Task t = {i + 1, 0, C, T[i], T[i]};
            tasks.push_back(t);
        }

        // 5. fix the rounding error
        correctU(tasks, cfg.targetU, cfg.tolerance);
        double U = totalUtilization(tasks);
        if (std::fabs(U - cfg.targetU) > cfg.tolerance) {
            res.rejections["U outside tolerance after correction"]++;
            continue;
        }

        // 6. EDF: schedulable if U <= 1 (D = T)
        if (!edfSchedulable(tasks)) {
            res.rejections["not schedulable under EDF (U > 1)"]++;
            continue;
        }

        res.ok = true;
        res.tasks = tasks;
        return res;
    }
    return res;   // ok == false: every attempt failed
} 


}