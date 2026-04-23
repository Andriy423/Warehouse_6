
#include <bur/plctypes.h>

#define TRUE 1
#define FALSE 0

#ifdef _DEFAULT_INCLUDES
	#include <AsDefault.h>
#endif

void _INIT ProgramInit(void)
{
	
	OPC_targetPosition = 55;
	
	STEP = ST_WAIT;
}

void _CYCLIC ProgramCyclic(void)
{
	
	if (OPC_btnEnergency == FALSE)
	{
		STEP = ST_ENERGENCY_STOP;
	}
	
	if (OPC_btnStart == TRUE && STEP != ST_ENERGENCY_STOP)
	{
		if (Action == TRUE)
		{
			STEP = ST2_START;
		} else
		{
	  		STEP = ST_START_CONVEYOR;
		}
	}
	
	if (OPC_btnStop == FALSE && STEP != ST_ENERGENCY_STOP)
	{
		STEP = ST_WAIT; 
	}
	
	
	MovingTriger_trig.CLK = OPC_movingX;
	
	F_TRIG(&MovingTriger_trig);
	
	MovingZTriger_trig.CLK = OPC_movingZ;
	
	F_TRIG(&MovingZTriger_trig);
	
	ExitTriger_trig.CLK = OPC_sensorExit;
	
	R_TRIG(&ExitTriger_trig);
	
	UnloadTriger_trig.CLK = OPC_sensorUnload;
	
	R_TRIG(&UnloadTriger_trig);
	
	LoadTriger_trig.CLK = OPC_sensorLoad;
	
	R_TRIG(&LoadTriger_trig);
	
	
	
	
	switch (STEP)
	{
		
		case ST_ENERGENCY_STOP:
			OPC_conveyorEntry = FALSE;
			OPC_conveyorLoad = FALSE;
			OPC_conveyorUnload = FALSE;
			OPC_conveyorExit = FALSE;
			break;
		
		case ST_WAIT:
			OPC_conveyorEntry = FALSE;
			OPC_conveyorLoad = FALSE;
			OPC_conveyorUnload = FALSE;
			OPC_conveyorExit = FALSE;
			break;
		
		case ST_START_CONVEYOR:
			if (OPC_sensorLoad == FALSE)
			{
				OPC_conveyorEntry = FALSE;
				OPC_conveyorLoad = FALSE;
			}
			if (OPC_targetPosition > 54 && OPC_movingX == FALSE && OPC_sensorEntry == FALSE)
			{
				OPC_conveyorEntry = TRUE;
				OPC_conveyorLoad = TRUE;
				if (OPC_sensorLoad == FALSE)
				{
					OPC_conveyorEntry = FALSE;
					OPC_conveyorLoad = FALSE;
					OPC_forksLeft = TRUE;
					STEP = ST_PALLET_LOADED;
				}
			}
        
			break;
		case ST_PALLET_LOADED:
			if (OPC_forksAtLeft == TRUE)
			{
				OPC_lift = TRUE;
				STEP = ST_LIFT_ACTIVE;
			}
			break;
		case ST_LIFT_ACTIVE:
			if (OPC_movingZ == TRUE)
			{
				OPC_forksLeft = FALSE;
				STEP = ST_LEFT_FORKS_INACTIVE;
			}
			break;
		case ST_LEFT_FORKS_INACTIVE:
			
			if (OPC_forksAtMiddle == TRUE)
			{
				if (OperatingMode == TRUE && InputManualMode != 0)
				{
					OPC_targetPosition = InputManualMode;
					Positions[InputManualMode - 1] = TRUE;
					STEP = ST_TARGET_POSITION;
				}else
				{	
					for (Index = 0; Index < 54; Index++)
					{
						if (Positions[Index] == 0)
						{
							OPC_targetPosition = Index + 1;
							Positions[Index] = 1;
							STEP = ST_TARGET_POSITION;
							break;
						}
					}
				}
				
			}
			break;
		case ST_TARGET_POSITION:
			if (MovingTriger_trig.Q == TRUE)
			{
				OPC_forksRight = TRUE;
				STEP = ST_RIGHT_FORKS_ACTIVE;
	  
			}
			break;
		case ST_RIGHT_FORKS_ACTIVE:
			if (OPC_forksAtRight == TRUE)
			{
				OPC_lift = FALSE;
				STEP = ST_LIFT_INACTIVE;
			}
        
			break;
		case ST_LIFT_INACTIVE:
			if (MovingZTriger_trig.Q == TRUE)
			{
				OPC_forksRight = FALSE;
				STEP = ST_RIGHT_FORKS_INACTIVE;
			}
        
			break;
		case ST_RIGHT_FORKS_INACTIVE:
			if (OperatingMode == TRUE && OPC_forksAtMiddle == TRUE)
			{
				OPC_targetPosition = 55;
	  			STEP = ST_WAIT;
			}
			
			if (Action == TRUE && OPC_forksAtMiddle == TRUE)
			{
				OPC_targetPosition = 55;
				Counter = 1;
				STEP = ST2_START;
				break;
			}
			if(OperatingMode == FALSE && OPC_forksAtMiddle == TRUE)
			{
				OPC_targetPosition = 55;
				STEP = ST_START_CONVEYOR;
			}
			
			break;
		
		case ST2_START:
			OPC_conveyorEntry = FALSE;
			OPC_conveyorLoad = FALSE;
			
			if (OPC_targetPosition > 54 && OPC_movingX == FALSE)
			{
				if (OperatingMode == TRUE && InputManualMode != 0)
				{
					Positions[InputManualMode - 1] = FALSE;
					STEP = ST2_FORKS_ACTIVE;
					OPC_targetPosition = InputManualMode;
				}else
				{
					for (Index = 0; Index < 54; Index++)
					{
						if (Positions[Index] == 1)
						{
							OPC_targetPosition = Index + 1;
							STEP = ST2_FORKS_ACTIVE;
							Positions[Index] = 0;
							break;
						}
					}
				}
				
			}
			break;
		case ST2_FORKS_ACTIVE:
			if (MovingTriger_trig.Q == TRUE)
			{
				OPC_forksRight = TRUE;
				STEP = ST2_LIFT_ACTIVE;
	  
			}
			break;
		case ST2_LIFT_ACTIVE:
			if (OPC_forksAtRight == TRUE)
			{
				OPC_lift = TRUE;
				STEP = ST2_FORKS_INACTIVE;
			}
			break;
		case ST2_FORKS_INACTIVE:
			if (OPC_movingZ == TRUE)
			{
				OPC_forksRight = FALSE;
				STEP = ST2_TARGET_POSITION;
			}
			break;
		case ST2_TARGET_POSITION:
			if(OPC_forksAtMiddle == TRUE)
			{
				OPC_targetPosition = 55;
				STEP = ST2_FORKS_ACTIVE2;
			}
			break;
		case ST2_FORKS_ACTIVE2:
			if (OPC_targetPosition > 54 && MovingTriger_trig.Q == TRUE)
			{
				OPC_forksRight = TRUE;
				STEP = ST2_LIFT_INACTIVE;
			}
			break;
		case ST2_LIFT_INACTIVE:
			if (OPC_forksAtRight == TRUE)
			{
				OPC_lift = FALSE;
				STEP = ST2_PALLET_UNLOADED;
			}
			break;
		case ST2_PALLET_UNLOADED:
			if (UnloadTriger_trig.Q == TRUE)
			{
				OPC_conveyorUnload = TRUE;
				OPC_conveyorExit = TRUE;
				OPC_forksRight = FALSE;
				STEP = ST2_STOP_CONVEYOR;
			}
			break;
		case ST2_STOP_CONVEYOR:
			if (OperatingMode == TRUE && OPC_forksAtMiddle == TRUE)
			{
				OPC_conveyorUnload = FALSE;
				OPC_conveyorExit = FALSE;
				STEP = ST_WAIT;
			}
			if(OperatingMode == FALSE && ExitTriger_trig.Q == TRUE)
			{
				OPC_conveyorUnload = FALSE;
				OPC_conveyorExit = FALSE;
				STEP = ST2_START;
			}
			break;
	}
	
	if (STEP == ST_ENERGENCY_STOP && OPC_btnEnergency == TRUE)
	{
		STEP = ST_WAIT;
	}

	
	
     
}

void _EXIT ProgramExit(void)
{

}

