"""Mixture of Universal Experts (arXiv:2603.04971) with CuTe DSL expert kernels."""

from .dispatch import DispatchPlan, build_plan
from .model import MoUEConfig, MoUEExperts, MoUETransformer
from .pool import ExpertPool, expert_ffn_cute, expert_ffn_reference
from .router import FastWeightState, RouteResult, UniversalRouter
from .topology import MoUETopology
from .uelb import (
    log_path_count,
    max_mean_ratio,
    standard_load_balance_loss,
    uelb_loss,
    universal_logit_bias,
)

__all__ = [
    "DispatchPlan",
    "ExpertPool",
    "FastWeightState",
    "MoUEConfig",
    "MoUEExperts",
    "MoUETopology",
    "MoUETransformer",
    "RouteResult",
    "UniversalRouter",
    "build_plan",
    "expert_ffn_cute",
    "expert_ffn_reference",
    "log_path_count",
    "max_mean_ratio",
    "standard_load_balance_loss",
    "uelb_loss",
    "universal_logit_bias",
]
