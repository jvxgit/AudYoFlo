#ifndef __IJVXNODE_H__
#define __IJVXNODE_H__

namespace AYF {
	JVX_INTERFACE IjvxNode: public IjvxSimpleNode, public AYF::IjvxSystemStatus
	{
	public:
		virtual JVX_CALLINGCONVENTION ~IjvxNode(){};	
	};
}

// Hint: earlier denoted as IjvxMainComponent. Since it has no function, the extra layer was removed.
// typedef IjvxNode IjvxMainComponent;

#endif
