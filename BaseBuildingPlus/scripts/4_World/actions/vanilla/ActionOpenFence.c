modded class ActionOpenFence
{
#ifdef EXPANSIONMODBASEBUILDING
    override bool Can(PlayerBase player, ActionTarget target, ItemBase item, int condition_mask)
    {
        if (target)
        {
            BBP_BASE gate = BBP_BASE.Cast(target.GetObject());
            if (gate && gate.isBBPDoor() && gate.ExpansionGetCodeLock() && !gate.BBPCanInteractDoor(target)) return false;
        }
        return super.Can(player, target, item, condition_mask);
    }
#endif

	override bool ActionCondition( PlayerBase player, ActionTarget target, ItemBase item )
	{
		Object targetObject = target.GetObject();
		BBP_BASE bbpbase = BBP_BASE.Cast( target.GetObject() );
		
		if(bbpbase != null)
		{
			if (!bbpbase.BBPCanInteractDoor(target)) return false;
			if ( bbpbase && bbpbase.CanCloseFence() )
			{
				return false;
			}
			
			if ( bbpbase && bbpbase.BBPGetTier() == 0 || bbpbase.BBPGetTier() == 69 )
			{
				if(bbpbase.IsBBPGate() && !bbpbase.isBBPDoor())
				{
					return false;
				}
			}
			
			if(bbpbase && !bbpbase.BBP_HasDoor())
			{
				if(!bbpbase.IsBBPGate())
				{
					return false;
				}
			}
			
			if ( bbpbase && bbpbase.CanOpenFence() )
			{
				if ( bbpbase.isWindow() && !bbpbase.isSmall())
				{
					if(!bbpbase.BBP_HasDoor())
					{
						return false;
					}
					
					if ( !bbpbase.HasProperDistanceBBPWindow( "inside2", player ) )
					{
						return false;
					}
				}
				if ( bbpbase.isWindow() && bbpbase.isSmall())
				{
					if(!bbpbase.BBP_HasDoor())
					{
						return false;
					}
					
					if ( bbpbase.HasProperDistanceBBP( "inside", player ) )
					{
						return true;
					}
					return false;
				}
				
				if ( bbpbase && bbpbase.isBBPDoor() && !bbpbase.isWindow())
				{
					if(!bbpbase.BBP_HasDoor())
					{
						return false;
					}
					
					if(bbpbase.BBP_HasDoor())
					{
						return true;
					}
				}
				
				return true;
			}
		}
		return super.ActionCondition(player, target, item);
	}
}