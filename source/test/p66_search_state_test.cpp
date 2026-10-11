#include "search.h"

int main()
{
    auto stateMember = &X265_NS::Search::m_p66State;
    auto snapshotFn  = &X265_NS::Search::p66SnapshotState;
    auto commitFn    = &X265_NS::Search::p66CommitState;

    (void)stateMember;
    (void)snapshotFn;
    (void)commitFn;

    return 0;
}
