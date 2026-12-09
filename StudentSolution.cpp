#include "acequia_manager.h"
#include "gate_controller.h"
#include <iostream>



void solveProblems(WaterManager& manager){

	GateController* ctrl = manager.getController();
	if (!ctrl) return;
	
	
	while (!manager.allResidentsSatisfied() && manager.hasStepsRemaining()){
        int step = manager.getStepCount();


	//Our group decided that 3 time intervals will help us achieve a high score
	//First Time Interval
        if (step <= 13)	
	
	
        {

            
	    //Check Gate Status for first interval	
	    ctrl->setOpening("CHK-1", 0.2);
	    ctrl->closeGate("CHK-2");

            //Opening the first 5 resident turn outs
	    //1A, 1B, 1C were priority to fill first, 2A and 2B are only slightly opened to prevent spills
            ctrl->setOpening("TO-1A", 1);
            ctrl->setOpening("TO-1B", 1);
            ctrl->setOpening("TO-1C", 1);
            ctrl->setOpening("TO-2A", 0.1);
            ctrl->setOpening("TO-2B", 0.1);

	    //Keeping 3A closed for this interval
            ctrl->closeGate("TO-3A");
        }

	if(13 < step && step < 27)
	{

	        //Check Gate Status for Second interval
		ctrl->setOpening("CHK-1", 0.8);
		ctrl->setOpening("CHK-2", 0.2);

		//Closing first 3 residents (not priority this interval)
		ctrl->closeGate("TO-1A");
		ctrl->closeGate("TO-1B");
		ctrl->closeGate("TO-1C");

		//2A and 2B are priority, with 3A receiving water slightly
		ctrl->setOpening("TO-2A", 1);
		ctrl->setOpening("TO-2B", 1);
		ctrl->setOpening("TO-3A", 0.2);
	}

	if(27 < step)
	{

		//NO Check gate changes, same as previous
		
		//Closing 2A and 2B, (3A priority)	
		ctrl->closeGate("TO-2A");
		ctrl->closeGate("TO-2B");

		//Opening last check gate for the last resident
		ctrl->setOpening("TO-3A", 1);
		ctrl->setOpening("CHK-2", 0.8);
	}
		

        std::cout<<"Step: " <<step <<std::endl;
        manager.printNetworkReport();
		
        //this moves the step forward
        manager.step();
    }
}
