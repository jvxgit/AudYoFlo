#ifndef __UMAINWINDOW_SPECIFIC_H__
#define __UMAINWINDOW_SPECIFIC_H__

#include <QMainWindow>
#include "jvx.h"
#include "common/CjvxProperties.h"
#include "pcg_exports_host.h"

class uMainWindow;
class configureHost_features;

class uMainWindow_specific: 
	public QMainWindow, // , public AYF::IjvxAutoDataConnect
	public AYF::IjvxProperties, public AYF::CjvxProperties, public AYF::CjvxObjectMin,
	public AYF::IjvxConfiguration, public genQtAudioHost
{
public:
	uMainWindow_specific();

private:

	uMainWindow* parentRef;
	QMenu* menuAlgorithms;

	AYF::IjvxInputConnector* in_au_node;
	AYF::IjvxOutputConnector* out_au_node;
	AYF::IjvxInputConnector* in_au_device;
	AYF::IjvxOutputConnector* out_au_device;
	AYF::IjvxConnectionMaster* master_au_device;

	AYF::IjvxDataConnectionProcess* theProcess;

	jvxSize the_conn_id;
	jvxSize the_bridge_dev2node;
	jvxSize the_bridge_node2dev;
	//jvxSize the_bridge_master;

		// To allow properties in this lib
#define JVX_OBJECT_ZERO_REFERENCE
#include "codeFragments/simplify/jvxInterfaceReference_simplify.h"
#undef JVX_OBJECT_ZERO_REFERENCE

#define JVX_PROPERTY_SIMPLIFY_OVERWRITE_SET
#include "codeFragments/simplify/jvxProperties_simplify.h"
#undef JVX_PROPERTY_SIMPLIFY_OVERWRITE_SET

	jvxErrorType set_property(jvxCallManagerProperties& callGate,
		const jvx::propertyRawPointerType::IjvxRawPointerType& rawPtr,
		const jvx::propertyAddress::IjvxPropertyAddress& ident,
		const jvx::propertyDetail::CjvxTranferDetail& detail)override;

	virtual jvxErrorType JVX_CALLINGCONVENTION put_configuration(jvxCallManagerConfiguration* callMan, AYF::IjvxConfigProcessor* processor,
		jvxHandle* sectionToContainAllSubsectionsForMe, const char* filename = "", jvxInt32 lineno = -1) override;

	virtual jvxErrorType JVX_CALLINGCONVENTION get_configuration(jvxCallManagerConfiguration* callMan,
		AYF::IjvxConfigProcessor* processor, jvxHandle* sectionWhereToAddAllSubsections) override;

	Q_OBJECT

protected:

	jvxComponentIdentification tpAll[JVX_COMPONENT_ALL_LIMIT];

	void updateWindow_specific(jvxCBitField prio);

	void init_specific(uMainWindow* par);

	jvxErrorType connect_specific();

	jvxErrorType bootup_negotiate_specific();

	jvxErrorType postbootup_specific();

	void bootDelayed_specific();

	jvxErrorType shutdown_specific();

	jvxErrorType pre_shutdown_specific();

#ifndef JVX_CONFIGURE_HOST_STATIC_NODE
	static void myComponentFilterCallback(jvxBool* doNotLoad, const char* module_name, jvxComponentType tp, jvxHandle* priv);
#endif

private:

	/*
	virtual jvxErrorType JVX_CALLINGCONVENTION request_new_connection_factory_to_be_added(
		AYF::IjvxDataConnections* connections, AYF::IjvxConnectorFactory* toadd, AYF::IjvxConnectionMasterFactory* toaddmaster);
	virtual jvxErrorType JVX_CALLINGCONVENTION request_new_connection_factory_to_be_removed(AYF::IjvxDataConnections* connections, AYF::IjvxConnectorFactory* toremove, AYF::IjvxConnectionMasterFactory* toremovemaster);
	*/

	void display_data_connections(AYF::IjvxDataConnections* connections);
public slots:

};

#endif
