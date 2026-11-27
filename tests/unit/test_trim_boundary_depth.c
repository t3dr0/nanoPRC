/* Copyright (C) 2023-2026 CascadiaVoxel LLC

    nanoPRC is free software: you can redistribute it and/or modify it under
    the terms of the GNU Affero General Public License as published by the
    Free Software Foundation, either version 3 of the License, or (at your
    option) any later version.

    nanoPRC is distributed in the hope that it will be useful, but WITHOUT
    ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
    FITNESS FOR A PARTICULAR PURPOSE. See the GNU Affero General Public
    License for more details.

    You should have received a copy of the GNU Affero General Public License
    along with nanoPRC. If not, see <https://www.gnu.org/licenses/>.
*/

/* The cells a trim boundary runs through are subdivided to a depth that depends on how many
   there are: each gives about 6 * 2^depth leaf triangles, and the leaves of the whole face are
   kept within PRC_TRIM_BOUNDARY_LEAF_BUDGET. A face with few boundary cells gets the full
   PRC_TRIM_BOUNDARY_SUBDIVIDE_MAX_DEPTH; one with thousands gets less, never below
   PRC_TRIM_BOUNDARY_SUBDIVIDE_MIN_DEPTH. A face with a fixed depth of 7 and a fine grid made
   1.5 million triangles from the boundary of one NURBS face. */

#include <stdint.h>
#include "prc_test.h"
#include "prc_api.h"
#include "prc_tessellation_exact_geom.h"

int
main(void)
{
    uint32_t n, last, d;

    PRC_TEST_BEGIN("trim_boundary_depth");

    /* Small faces keep the full depth */
    PRC_ASSERT_EQ(prc_trim_boundary_subdivide_depth(0), PRC_TRIM_BOUNDARY_SUBDIVIDE_MAX_DEPTH);
    PRC_ASSERT_EQ(prc_trim_boundary_subdivide_depth(10), PRC_TRIM_BOUNDARY_SUBDIVIDE_MAX_DEPTH);

    /* A NURBS face on a 32 x 128 grid with 312 boundary cells: 312 * 6 * 2^4 is within the
       budget of 50,000 leaves and 312 * 6 * 2^5 is not */
    PRC_ASSERT_EQ(prc_trim_boundary_subdivide_depth(312), 4);

    /* On a 32 x 1024 grid about 2,000 cells are on the boundary: the 2^2 that fits */
    PRC_ASSERT_EQ(prc_trim_boundary_subdivide_depth(2000), 2);

    /* However many, never below the minimum */
    PRC_ASSERT_EQ(prc_trim_boundary_subdivide_depth(1000000), PRC_TRIM_BOUNDARY_SUBDIVIDE_MIN_DEPTH);

    /* Never deeper for more cells, and the leaves stay within the budget unless at the minimum */
    last = PRC_TRIM_BOUNDARY_SUBDIVIDE_MAX_DEPTH;
    for (n = 0; n < 20000; n += 7)
    {
        d = prc_trim_boundary_subdivide_depth(n);
        PRC_ASSERT(d <= last);
        PRC_ASSERT(d >= PRC_TRIM_BOUNDARY_SUBDIVIDE_MIN_DEPTH);
        PRC_ASSERT(d <= PRC_TRIM_BOUNDARY_SUBDIVIDE_MAX_DEPTH);
        if (d > PRC_TRIM_BOUNDARY_SUBDIVIDE_MIN_DEPTH)
            PRC_ASSERT((double)n * 6.0 * (double)(1u << d) <= (double)PRC_TRIM_BOUNDARY_LEAF_BUDGET);
        last = d;
    }

    PRC_TEST_END;
}
