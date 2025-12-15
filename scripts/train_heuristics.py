"""Train/export Converge intent heuristics to ONNX.

Phase 7: "Micro-DAG" routing model

We train a classic TF-IDF + Logistic Regression intent classifier and export it
to ONNX for fast, on-device inference.

Outputs:
- router.onnx
- router_labels.json (index -> label)

Usage:
    ./.venv/bin/python scripts/train_heuristics.py --out converge-core/assets/router

Recommended interpreter:
    Python 3.13 (or 3.12). Avoid Python 3.14 no-GIL builds for this toolchain.

Dependencies:
  pip install scikit-learn skl2onnx numpy
"""

from __future__ import annotations

import argparse
import json
from pathlib import Path


# 1) Define the "Micro-DAG" routing logic dataset
# In a real app, load this from a JSON dataset.
TRAINING_DATA: list[tuple[str, str]] = [
    ("show me news", "NODE_NEWS_FETCH"),
    ("get rss feed", "NODE_NEWS_FETCH"),
    ("what is happening in tech", "NODE_NEWS_FETCH"),
    ("check my bank balance", "NODE_FINANCE_SYNC"),
    ("refresh plaid accounts", "NODE_FINANCE_SYNC"),
    ("what is my credit score", "NODE_FINANCE_SYNC"),
    ("upload this pdf", "NODE_INGEST_DOC"),
    ("scan this syllabus", "NODE_INGEST_DOC"),
    ("parse schedule from file", "NODE_INGEST_DOC"),
    ("connect linkedin", "NODE_SOCIAL_SYNC"),
    ("sync social accounts", "NODE_SOCIAL_SYNC"),
]


def train_and_export(*, out_dir: Path, max_features: int = 150) -> None:
    # Import heavy deps only inside the function so the script can show a clean
    # error message if missing.
    import numpy as np  # noqa: F401
    from sklearn.feature_extraction.text import TfidfVectorizer
    from sklearn.linear_model import LogisticRegression
    from sklearn.pipeline import Pipeline

    from skl2onnx import convert_sklearn
    from skl2onnx.common.data_types import StringTensorType

    queries, labels = zip(*TRAINING_DATA)

    # 2) Create a pipeline: Tokenize -> Vectorize -> Classify
    # LogisticRegression is lightweight and supports probability output.
    pipeline = Pipeline(
        [
            ("tfidf", TfidfVectorizer(max_features=max_features)),
            (
                "clf",
                LogisticRegression(
                    multi_class="multinomial",
                    solver="lbfgs",
                    max_iter=1000,
                ),
            ),
        ]
    )

    print(f"Training on {len(queries)} samples...")
    pipeline.fit(list(queries), list(labels))

    # 3) Convert to ONNX
    # Input is a single string, shape [N, 1]. We'll run with N=1 at runtime.
    initial_type = [("string_input", StringTensorType([None, 1]))]

    # Export raw probability tensor (not a map), to keep C++ extraction simple.
    onnx_model = convert_sklearn(
        pipeline,
        initial_types=initial_type,
        options={"zipmap": False},
    )

    out_dir.mkdir(parents=True, exist_ok=True)
    onnx_path = out_dir / "router.onnx"
    labels_path = out_dir / "router_labels.json"

    # 4) Save
    onnx_path.write_bytes(onnx_model.SerializeToString())
    print(f"✅ Exported {onnx_path}")

    # Save label map for C++ to decode outputs (argmax index -> node ID).
    label_map = {int(i): str(label) for i, label in enumerate(pipeline.classes_)}
    labels_path.write_text(json.dumps(label_map, indent=2) + "\n", encoding="utf-8")
    print(f"✅ Exported {labels_path}")


def main() -> int:
    parser = argparse.ArgumentParser()
    parser.add_argument(
        "--out",
        dest="out",
        default="converge-core/assets/router",
        help="Output directory (default: converge-core/assets/router)",
    )
    parser.add_argument(
        "--max-features",
        dest="max_features",
        type=int,
        default=150,
        help="TF-IDF max_features (default: 150)",
    )
    args = parser.parse_args()

    try:
        train_and_export(out_dir=Path(args.out), max_features=int(args.max_features))
    except ImportError as e:
        print("❌ Missing dependencies.")
        print("   Install with: pip install scikit-learn skl2onnx numpy")
        print(f"   Details: {e}")
        return 2

    return 0


if __name__ == "__main__":
    raise SystemExit(main())
