"""Check coverage and Qt substitutions in the offline desktop UI catalog."""

import ast
from collections import Counter
import json
from pathlib import Path
import re
import unittest


ROOT = Path(__file__).resolve().parents[1]
LITERAL = r'"(?:\\.|[^"\\])*"'
UI_TEXT = re.compile(rf'\buiText\(\s*((?:{LITERAL}\s*)+)\)')
SUBSTITUTION = re.compile(r'%(?:L?[1-9]\d?|n)(?!\d)')
MARKUP = re.compile(r'<(?:[A-Za-z]|/)[^<>]*>')


class UiCatalogTest(unittest.TestCase):
    def test_english_catalog_matches_source_calls(self):
        catalog = json.loads((ROOT / 'resources/i18n/ppm_en.json').read_text(encoding='utf-8'))
        sources = [ROOT / 'src/main.cpp']
        for folder, extensions in [('ui', ('cpp', 'h', 'mm')), ('updates', ('cpp',))]:
            for extension in extensions:
                sources.extend((ROOT / 'src' / folder).glob(f'*.{extension}'))
        keys = {
            ''.join(ast.literal_eval(literal) for literal in re.findall(LITERAL, match.group(1)))
            for source in sources
            for match in UI_TEXT.finditer(source.read_text(encoding='utf-8'))
        }
        self.assertEqual(keys, set(catalog))
        for key, value in catalog.items():
            with self.subTest(key=key):
                self.assertTrue(value.strip())
                self.assertNotRegex(value, r'[가-힣\uFFFD\x00]')
                self.assertEqual(Counter(SUBSTITUTION.findall(key)), Counter(SUBSTITUTION.findall(value)))
                self.assertEqual(MARKUP.findall(key), MARKUP.findall(value))


if __name__ == '__main__':
    unittest.main()
