"""Testes offline do catálogo e das políticas de download; sem acesso à rede."""
import copy
import json
import sys
import tempfile
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
from manage_dependencies import (
    DEFAULT_CATALOG, DependencyError, load_catalog, select_sources
)


class DependencyCatalogTests(unittest.TestCase):
    def setUp(self):
        self.catalog = load_catalog(DEFAULT_CATALOG)

    def with_catalog(self, modified):
        with tempfile.TemporaryDirectory() as folder:
            path = Path(folder) / "bad.json"
            path.write_text(json.dumps(modified), encoding="utf-8")
            return load_catalog(path)

    def test_manifest_has_22_candidates(self):
        self.assertEqual(len(self.catalog["dependencies"]), 22)

    def test_four_automatic_groups(self):
        expected = {"core", "media", "graphics", "ai"}
        groups = {d["group"] for d in select_sources(self.catalog)}
        self.assertEqual(groups, expected)

    def test_heavy_blender_disabled_by_default(self):
        self.assertNotIn("blender", [d["id"] for d in select_sources(self.catalog)])
        self.assertEqual(select_sources(self.catalog, name="blender", include_heavy=True)[0]["id"], "blender")

    def test_core_has_mlt_and_libopenshot(self):
        names = {d["id"] for d in select_sources(self.catalog, group="core")}
        self.assertTrue({"mlt", "libopenshot", "ffmpeg"} <= names)

    def test_unknown_group_rejected(self):
        with self.assertRaises(DependencyError):
            select_sources(self.catalog, group="random")

    def test_unknown_id_rejected(self):
        with self.assertRaises(DependencyError):
            select_sources(self.catalog, name="not-real")

    def test_duplicate_id_rejected(self):
        modified = copy.deepcopy(self.catalog)
        modified["dependencies"][1]["id"] = modified["dependencies"][0]["id"]
        with self.assertRaises(DependencyError):
            self.with_catalog(modified)

    def test_unsafe_path_id_rejected(self):
        modified = copy.deepcopy(self.catalog)
        modified["dependencies"][0]["id"] = "../../outside"
        with self.assertRaises(DependencyError):
            self.with_catalog(modified)

    def test_unsafe_repository_rejected(self):
        modified = copy.deepcopy(self.catalog)
        modified["dependencies"][0]["repository"] = "evil/../../outside"
        with self.assertRaises(DependencyError):
            self.with_catalog(modified)

    def test_invalid_sha_rejected(self):
        modified = copy.deepcopy(self.catalog)
        modified["dependencies"][0]["sha"] = "HEAD"
        with self.assertRaises(DependencyError):
            self.with_catalog(modified)

    def test_invalid_ref_rejected(self):
        modified = copy.deepcopy(self.catalog)
        modified["dependencies"][0]["ref"] = "main; echo x"
        with self.assertRaises(DependencyError):
            self.with_catalog(modified)

    def test_license_metadata_present_for_all(self):
        for dep in self.catalog["dependencies"]:
            with self.subTest(dep=dep["id"]):
                self.assertTrue(dep["license"])
                self.assertIsInstance(dep["licenseReview"], bool)

    def test_piper_is_flagged_for_license_review(self):
        dep = select_sources(self.catalog, name="piper")[0]
        self.assertTrue(dep["licenseReview"])
        self.assertEqual(dep["group"], "ai")


if __name__ == "__main__":
    unittest.main()
