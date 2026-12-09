class Solution:
    def matchReplacement(self, s: str, sub: str, mappings: List[List[str]]) -> bool:
        # map each alphanumeric char to a bit index
        def b(c):
            o = ord(c)
            if o <= 57: return o - 48
            if o <= 90: return o - 55
            return o - 61

        # initialize bitmask: each char can always match itself
        m = [1 << i for i in range(62)]
        
        # set allowed replacement bits for each old -> new pair
        for u, v in mappings:
            m[b(u)] |= 1 << b(v)

        n, k = len(s), len(sub)
        # precompute bit positions for s and masks for sub
        p = [1 << b(c) for c in s]
        q = [m[b(c)] for c in sub]

        # slide window and verify alignment via bitwise AND
        for i in range(n - k + 1):
            ok = True
            for j in range(k):
                if not (q[j] & p[i + j]):
                    ok = False
                    break
            if ok:
                return True

        return False