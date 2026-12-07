#include "acequia_manager.h"
#include "gate_controller.h"
#include <iostream>



void solveProblems(WaterManager& manager)
{
	GateController* ctrl = manager.getController();
    if (!ctrl) return;

    while (!manager.allResidentsSatisfied() && manager.hasStepsRemaining()) 
    {
        int step = manager.getStepCount();

        if (step <= 13) 
	
	
        {
            ctrl->setOpening("CHK-1", 0.2);
	    ctrl->closeGate("CHK-2");

            // Open the resident turnouts 
            ctrl->setOpening("TO-1A", 1);
            ctrl->setOpening("TO-1B", 1);
            ctrl->setOpening("TO-1C", 1);

            
            ctrl->setOpening("TO-2A", 0.1);
            ctrl->setOpening("TO-2B", 0.1);
            ctrl->closeGate("TO-3A");
        }

	if(13 < step && step < 27)
	{

	//Close previous gates
		ctrl->setOpening("CHK-1", 0.8);
		ctrl->setOpening("CHK-2", 0.2);
		ctrl->closeGate("TO-1A");
		ctrl->closeGate("TO-1B");
		ctrl->closeGate("TO-1C");

	//Open to the 2nd check gate residents
		ctrl->setOpening("TO-2A", 1);
		ctrl->setOpening("TO-2B", 1);
		ctrl->setOpening("TO-3A", 0.2);
	}

	if(27 < step)
	{
	//Closing previous gates
		ctrl->closeGate("TO-2A");
		ctrl->closeGate("TO-2B");

	//Opening last check gate for the last resident
		ctrl->setOpening("TO-3A", 1);
		ctrl->setOpening("CHK-2", 0.8);
	}
		

		//maybe print each step
        std::cout<<"Step: " <<step <<std::endl;
        manager.printNetworkReport();
		
        //this moves the step forward
        manager.step();
    }
}
