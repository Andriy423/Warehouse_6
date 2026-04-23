
#include <bur/plctypes.h>

#define TRUE 1
#define FALSE 0

#ifdef _DEFAULT_INCLUDES
	#include <AsDefault.h>
#endif

void _INIT ProgramInit(void)
{
	
	STEP = ST_WAIT;
	
	HeightCaptured = 0;
	
	OPC_loadedCounter = 0;
	
	OPC_btnStart = 0;

}

void _CYCLIC ProgramCyclic(void)
{
	
	RightTriger_trig.CLK = OPC_sensorRight;
	LeftTriger_trig.CLK = OPC_sensorLeft;
	
	R_TRIG(&RightTriger_trig);
	R_TRIG(&LeftTriger_trig);
	
	if (OPC_btnEnergency == FALSE)
	{
		STEP = ST_ENERGENCY_STOP;
	}

	if (OPC_btnStart == TRUE && STEP != ST_ENERGENCY_STOP)
	{
		STEP = ST_START_CONVEYOR;
		OPC_conveyorRight = 1;
		OPC_conveyorLeft = 1;
	}
	if (OPC_btnStop == FALSE && STEP != ST_ENERGENCY_STOP)
	{
		STEP = ST_WAIT;
	}
	if (OPC_btnReset == TRUE && STEP != ST_ENERGENCY_STOP)
	{
		OPC_loadedCounter = 0;
	}

	
	
	switch (STEP)
	{
		case ST_ENERGENCY_STOP:
			OPC_conveyorLeft = 0;
			OPC_conveyorRight = 0;
			OPC_conveyorEntry = 0;
			OPC_conveyorLoad = 0;
			OPC_transLeft = 0;
			OPC_transRight = 0;
			if (OPC_btnEnergency == TRUE)
			{
				STEP = ST_WAIT;
			}
			break;
		case ST_WAIT:
			OPC_conveyorLeft = 0;
			OPC_conveyorRight = 0;
			OPC_conveyorEntry = 0;
			OPC_conveyorLoad = 0;
			OPC_transLeft = 0;
			OPC_transRight = 0;
			break;
		case ST_START_CONVEYOR:
		
			OPC_conveyorEntry = TRUE;
			OPC_conveyorLoad = TRUE;
			
			if (OPC_sensorLoad > 1.5 && !HeightCaptured)
			{
				BoxHeight = OPC_sensorLoad;
			
				HeightCaptured = 1;
			}
			
			if (OPC_sensorLoaded == TRUE)
			{
				OPC_conveyorEntry = FALSE;
				OPC_conveyorLoad = FALSE;
				STEP = ST_BOX_LOADED;
	  
			}
			break;
		case ST_BOX_LOADED:
			if (BoxHeight > 3)
			{
				OPC_transLeft = 1;
				STEP = ST_BOX_TRANSFERED;
			} else if (BoxHeight > 0 && BoxHeight < 3)
			{
	  			OPC_transRight = 1;
				STEP = ST_BOX_TRANSFERED;
			}
        
			break;
		case ST_BOX_TRANSFERED:
			if (RightTriger_trig.Q || LeftTriger_trig.Q)
			{
				STEP = ST_START_CONVEYOR;
				OPC_transLeft = 0;
				OPC_transRight = 0;
				OPC_loadedCounter += 1;
				BoxHeight = 0;
				HeightCaptured = 0;
			}
			break;

	}
     
}

void _EXIT ProgramExit(void)
{

}

